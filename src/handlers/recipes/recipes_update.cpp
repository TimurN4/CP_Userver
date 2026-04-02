#include <handlers/recipes/recipes_update.hpp>
#include <dto/recipe_update.hpp>
#include <validators/validators.hpp>

#include <userver/storages/postgres/cluster.hpp>

namespace foodgram::handlers::recipe::update {

userver::formats::json::Value Handler::HandleRequestJsonThrow(
    const userver::server::http::HttpRequest& request,
    const userver::formats::json::Value& request_json,
    userver::server::request::RequestContext& context
) const {
    userver::formats::json::ValueBuilder ans;
    foodgram::dto::RecipeUpdateDTO recipe = request_json["recipes"].As<foodgram::dto::RecipeUpdateDTO>();
    foodgram::validators::validate(recipe);
    try
    {
        auto query = GetPg().Execute(
            userver::storages::postgres::ClusterHostType::kMaster,
            sql::kRecipeUpdate,
            context.GetData<std::int32_t>("id"),
            std::stoi(request.GetPathArg("id")),
            *recipe.ingredients,
            *recipe.amounts,
            *recipe.name,
            *recipe.description
        );
        ans["recipe"]["status"] = query.AsSingleRow<std::string>();
    }
    catch(const std::exception& e)
    {
        ans["recipe"]["status"] = "Failed";
        ans["recipe"]["details"] = e.what();
    }
    return ans.ExtractValue();
}

} // end namespace foodgram::handlers::recipe::update