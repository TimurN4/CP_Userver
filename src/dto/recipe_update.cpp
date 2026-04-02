#include <dto/recipe_update.hpp>
#include <userver/formats/parse/common_containers.hpp>

namespace foodgram::dto {

RecipeUpdateDTO Parse(const userver::formats::json::Value& json, userver::formats::parse::To<RecipeUpdateDTO>) {
    RecipeUpdateDTO recipe;
    recipe.name = json["name"].As<std::optional<std::string>>();
    recipe.description = json["description"].As<std::optional<std::string>>();
    if(json.HasMember("ingredients")) {
        recipe.ingredients = std::vector<std::string>{};
        recipe.amounts = std::vector<std::int32_t>{};
        for(const auto& ingredient : json["ingredients"]) {
            if(ingredient.HasMember("name")) {
                recipe.ingredients->push_back(ingredient["name"].As<std::string>());
            }
            if(ingredient.HasMember("amount")) {
                recipe.amounts->push_back(ingredient["amount"].As<std::int32_t>());
            }
        }
    }
    return recipe;
}

userver::formats::json::Value
Serialize(const RecipeUpdateDTO& recipe, userver::formats::serialize::To<userver::formats::json::Value>);

} // namespace foodgram::dto