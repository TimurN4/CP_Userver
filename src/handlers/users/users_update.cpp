#include <handlers/users/users_update.hpp>

#include <foodgram/sql_queries.hpp>
#include <dto/user_update.hpp>
#include <utils/random.hpp>
#include <validators/validators.hpp>

#include <userver/formats/json/value_builder.hpp>
#include <userver/crypto/hash.hpp>

namespace foodgram::handlers::user::update {

userver::formats::json::Value Handler::HandleRequestJsonThrow(
    const userver::server::http::HttpRequest& request,
    const userver::formats::json::Value& request_json,
    userver::server::request::RequestContext& context
) const {
    userver::formats::json::ValueBuilder ans;   
    // GetPg().Execute(
    //     userver::storages::postgres::ClusterHostType::kMaster,
    //     sql::kTest,
    //     std::optional<std::string>{}
    // );
    // ans["result"] = "all good";
    // return ans.ExtractValue();

    if(context.GetData<std::int32_t>("id") != std::stoi(request.GetPathArg("id"))) {
        request.SetResponseStatus(userver::server::http::HttpStatus::kForbidden);
        ans["err"] = "You can change only your own account";
        return ans.ExtractValue();
    }

    foodgram::dto::UserUpdateDTO user = request_json["user"].As<foodgram::dto::UserUpdateDTO>();
    foodgram::validators::validate(user);
    // try
    // {
    //     foogram::va
    // }
    // catch(const std::exception& e)
    // {
    //     std::cerr << e.what() << '\n';
    // }
    
    std::optional<std::string> new_salt, new_password_hash;
    if(user.password != std::nullopt) {
        new_salt = foodgram::utils::GenerateSalt();
        new_password_hash = userver::crypto::hash::Sha256(*user.password + *new_salt);
    }

    GetPg().Execute(
        userver::storages::postgres::ClusterHostType::kMaster,
        sql::kUserUpdate,
        context.GetData<std::int32_t>("id"),
        user.user_name,
        user.bio,
        user.email,
        new_password_hash,
        new_salt
    );
    ans["user"] = "Your profile has been updated";
    return ans.ExtractValue();
}


} // end namespace::handlers::user::update