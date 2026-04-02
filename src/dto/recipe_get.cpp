#include <dto/recipe_get.hpp>

namespace foodgram::dto {

RecipeGetDTO Parse(const userver::formats::json::Value& json, userver::formats::parse::To<RecipeGetDTO>);

// userver::formats::json::Value
// Serialize(RecipeGetDTO& recipe, userver::formats::serialize::To<userver::formats::json::Value>) {
//     userver::formats::json::ValueBuilder ans;
//     ans["author_name"] = recipe.author_name;
//     ans["recipe_name"] = recipe.recipe_name;
//     ans["description"] = recipe.description;
//     auto ingredients = ans["ingredients"];
//     for(int i = 0; i < recipe.ingredients.size(); ++i) {
//         auto ingredient_name = ingredients[recipe.ingredients[i]];
//         ingredient_name.PushBack(ingredient_name.ExtractValue());
//     }
//     ans["last_updated"] = recipe.last_updated;
//     return ans.ExtractValue();
// }

} // namespace foodgram::dto