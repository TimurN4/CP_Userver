#include "recipe.hpp"

#include <userver/formats/serialize/common_containers.hpp>

namespace foodgram::models {

userver::formats::json::Value
Serialize(const Recipe& ingredient, userver::formats::serialize::To<userver::formats::json::Value>);

} // end namespace foodgram::models