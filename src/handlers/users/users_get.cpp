#include "users_get.hpp"
#include "models/user.hpp"

#include <foodgram/sql_queries.hpp>
#include <userver/formats/json/value_builder.hpp>

namespace foodgram::handlers::user::get {

userver::formats::json::Value Handler::HandleRequestJsonThrow(
    const userver::server::http::HttpRequest& request,
    const userver::formats::json::Value& request_json,
    userver::server::request::RequestContext& context
) const {
    // auto user_id = request.GetPathArg("id");
    // // auto result = GetPg().Execute(
    // //     userver::storages::postgres::ClusterHostType::kMaster,
    // //     "SELECT * FROM users WHERE user_id = $1",
    // //     user_id
    // // );
    // auto result = GetPg().Execute(
    //     userver::storages::postgres::ClusterHostType::kMaster,
    //     "SELECT * FROM users WHERE user_id = 1"
    // );
    

    // auto user = result.AsSingleRow<foodgram::models::User>(userver::storages::postgres::kRowTag);
    // userver::formats::json::ValueBuilder builder;
    // builder["user"] = user.user_name;
    // builder["temp"] = context.GetData<std::string>("id");

    // return builder.ExtractValue();
    userver::formats::json::ValueBuilder ans;
    ans["result"] = "All good";
    return ans.ExtractValue();
}

}