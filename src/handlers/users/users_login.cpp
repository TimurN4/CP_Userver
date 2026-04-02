#include <handlers/users/users_login.hpp>
#include <dto/user_login.hpp>
#include <utils/jwt.hpp>

#include <userver/crypto/hash.hpp>
#include <foodgram/sql_queries.hpp>
#include <userver/formats/json/value_builder.hpp>

namespace foodgram::handlers::user::login {

userver::formats::json::Value Handler::HandleRequestJsonThrow(
    const userver::server::http::HttpRequest& request,
    const userver::formats::json::Value& request_json,
    userver::server::request::RequestContext& context
) const {
    userver::formats::json::ValueBuilder ans;

    const dto::UserLoginDTO user  = request_json["user"].As<dto::UserLoginDTO>();
    auto query = GetPg().Execute(
        userver::storages::postgres::ClusterHostType::kSlave,
        sql::kUserGetLoginInfoByEmail,
        user.email
    );

    struct auth_data
    {
        std::int32_t user_id;
        std::string salt;
        std::string password_hash;
    };
    
    if(query.IsEmpty()) {
        request.SetResponseStatus(userver::server::http::HttpStatus::kInternalServerError);
        ans["user"]["error"] = "Email not found";
        return ans.ExtractValue();
    }
    auto query_result = query.AsSingleRow<auth_data>(userver::storages::postgres::kRowTag);
    auto coded_password = userver::crypto::hash::Sha256(user.password + query_result.salt);
    if(coded_password != query_result.password_hash) {
        request.SetResponseStatus(userver::server::http::HttpStatus::kInternalServerError);
        ans["user"]["error"] = "Wrong password";
        return ans.ExtractValue();
    }
    ans["user"]["user_id"] = query_result.user_id;
    ans["user"]["token"] = foodgram::utils::GenerateJWT(query_result.user_id);
    return ans.ExtractValue();
}

} // end namespace::handlers