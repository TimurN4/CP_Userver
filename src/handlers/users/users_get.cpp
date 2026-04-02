#include "users_get.hpp"
#include "models/user.hpp"

#include <foodgram/sql_queries.hpp>
#include <userver/formats/json/value_builder.hpp>
#include <dto/user.hpp>

namespace foodgram::handlers::user::get {

userver::formats::json::Value Handler::HandleRequestJsonThrow(
    const userver::server::http::HttpRequest& request,
    const userver::formats::json::Value& request_json,
    userver::server::request::RequestContext& context
) const {
    userver::formats::json::ValueBuilder ans;

    try
    {
        auto query_result = GetPg().Execute(
            userver::storages::postgres::ClusterHostType::kSlave,
            sql::kUserGetFullInfoById,
            std::stoi(request.GetPathArg("id"))
        );
        
        ans["user"] = query_result.AsSingleRow<foodgram::dto::UserDTO>(userver::storages::postgres::kRowTag);
    }
    catch(const std::exception& e)
    {   
        request.SetResponseStatus(userver::server::http::HttpStatus::kInternalServerError);
        ans["err"] = e.what();
    }

    return ans.ExtractValue();
}

}