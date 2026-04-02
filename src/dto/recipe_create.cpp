#include <dto/recipe_create.hpp>

namespace foodgram::dto {

RecipeCreateDTO Parse(const userver::formats::json::Value& json, userver::formats::parse::To<RecipeCreateDTO>) {
    RecipeCreateDTO recipe;
    recipe.name = json["name"].As<std::string>();
    recipe.description = json["description"].As<std::string>();
    for(const auto& ingredient : json["ingredients"]) {
        recipe.ingredients.push_back(ingredient["name"].As<std::string>());
        recipe.amounts.push_back(ingredient["amount"].As<std::int32_t>());
    }
    return recipe;
}

userver::formats::json::Value
Serialize(const RecipeCreateDTO& recipe, userver::formats::serialize::To<userver::formats::json::Value>);

} // namespace foodgram::dto