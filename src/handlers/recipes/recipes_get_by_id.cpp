#include <chrono>
#include <userver/decimal64/decimal64.hpp>

#include <handlers/recipes/recipes_get_by_id.hpp>

#include <userver/storages/postgres/cluster.hpp>
#include <dto/recipe_get.hpp>

namespace foodgram::handlers::recipe::get::id {

userver::formats::json::Value Handler::HandleRequestJsonThrow(
    const userver::server::http::HttpRequest& request,
    const userver::formats::json::Value& request_json,
    userver::server::request::RequestContext& context
) const {
    userver::formats::json::ValueBuilder ans;

    auto query = GetPg().Execute(
        userver::storages::postgres::ClusterHostType::kSlave,
        sql::kRecipeGet,
        std::stoi(request.GetPathArg("id"))
    );

    struct FlatRow {
        std::string user_name;
        std::string recipe_name;
        std::string description;
        std::string ingredient_name;
        bool is_organic;
        userver::decimal64::Decimal<2> amount;
        std::chrono::system_clock::time_point last_updated;

        auto Introspect() { return std::tie(user_name, recipe_name, description, ingredient_name, is_organic, amount, last_updated); }
    };
    auto query_result = query.AsContainer<std::vector<FlatRow>>(userver::storages::postgres::kRowTag);
    if(query_result.empty()) {
        ans["recipe"] = "No such recipe";
    } else {
        ans["author_name"] = std::move(query_result[0].user_name);
        ans["recipe_name"] = std::move(query_result[0].recipe_name);
        ans["description"] = std::move(query_result[0].description);
        ans["last_updated"] = query_result[0].last_updated;
        auto ingredients = ans["ingredients"];
        for(auto& row : query_result) {
            userver::formats::json::ValueBuilder ingredient;
            auto name = ingredient[std::move(row.ingredient_name)];
            name["amount"] = row.amount;
            name["is_organic"] = row.is_organic;
            ingredients.PushBack(ingredient.ExtractValue());
        }
    }
    return ans.ExtractValue();
}

} // end namespace foodgram::handlers::recipe::get::id