#include "ingredient_recipe.hpp"

#include <userver/formats/serialize/common_containers.hpp>

namespace foodgram::models {

userver::formats::json::Value
Serialize(const Ingredient_Recipe& ingredient_recipe, userver::formats::serialize::To<userver::formats::json::Value>);

} // end namespace foodgram::models