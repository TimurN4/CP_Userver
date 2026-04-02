#include <handlers/users/users_delete.hpp>

#include <foodgram/sql_queries.hpp>
#include <userver/formats/json/value_builder.hpp>

namespace foodgram::handlers::user::del {

userver::formats::json::Value Handler::HandleRequestJsonThrow(
    const userver::server::http::HttpRequest& request,
    const userver::formats::json::Value& request_json,
    userver::server::request::RequestContext& context
) const {
    userver::formats::json::ValueBuilder ans;

    if(context.GetData<std::int32_t>("id") != std::stoi(request.GetPathArg("id"))) {
        request.SetResponseStatus(userver::server::http::HttpStatus::kForbidden);
        ans["err"] = "You can delete only your own account";
        return ans.ExtractValue();
    }

    try
    {
        auto query_result = GetPg().Execute(
            userver::storages::postgres::ClusterHostType::kSlave,
            sql::kUserDelete,
            std::stoi(request.GetPathArg("id"))
        );
        
        ans["user"] = "Your profile has been deleted";
    }
    catch(const std::exception& e)
    {   
        request.SetResponseStatus(userver::server::http::HttpStatus::kInternalServerError);
        ans["err"] = e.what();
    }

    return ans.ExtractValue();
}

} // end namespace::handlers::user::delete