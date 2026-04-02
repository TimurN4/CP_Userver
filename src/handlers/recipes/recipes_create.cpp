#include <handlers/recipes/recipes_create.hpp>
#include <dto/recipe_create.hpp>
#include <validators/validators.hpp>

namespace foodgram::handlers::recipe::create {


userver::formats::json::Value Handler::HandleRequestJsonThrow(
    const userver::server::http::HttpRequest& request,
    const userver::formats::json::Value& request_json,
    userver::server::request::RequestContext& context
) const {
    userver::formats::json::ValueBuilder ans;

    foodgram::dto::RecipeCreateDTO recipe = request_json["recipes"].As<foodgram::dto::RecipeCreateDTO>();
    foodgram::validators::validate(recipe);

    try
    {
        auto query_result = GetPg().Execute(
            userver::storages::postgres::ClusterHostType::kMaster,
            sql::kRecipeCreate,
            context.GetData<std::int32_t>("id"),
            recipe.name,
            recipe.description,
            recipe.ingredients,
            recipe.amounts
        );
        ans["recipe"] = "Your recipe was created";
    }
    catch(const std::exception& e)
    {
        ans["err"] = e.what();
    }
    

    return ans.ExtractValue();
}


} // end namespace foodgram::handlers::recipe::create