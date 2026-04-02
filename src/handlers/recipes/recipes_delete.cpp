#include <handlers/recipes/recipes_delete.hpp>

#include <foodgram/sql_queries.hpp>
#include <userver/formats/json/value_builder.hpp>
#include <userver/storages/postgres/cluster.hpp>
#include <userver/formats/parse/common_containers.hpp>


namespace foodgram::handlers::recipe::del {

userver::formats::json::Value Handler::HandleRequestJsonThrow(
    const userver::server::http::HttpRequest& request,
    const userver::formats::json::Value& request_json,
    userver::server::request::RequestContext& context
) const {
    userver::formats::json::ValueBuilder ans;

    auto query = GetPg().Execute(
        userver::storages::postgres::ClusterHostType::kMaster,
        sql::kRecipeDelete,
        context.GetData<std::int32_t>("id"),
        std::stoi(request.GetPathArg("id"))
    );
    auto query_result = query.AsOptionalSingleRow<std::int32_t>();
    ans["recipe"] = query_result == std::nullopt ? "You have no such recipe" : "your recipe has been deleted";
    return ans.ExtractValue();
}

} // end namespace foodgram::handlers::recipe::delete