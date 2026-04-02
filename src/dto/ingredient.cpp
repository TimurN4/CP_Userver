#include <dto/ingredient.hpp>

namespace foodgram::dto {

IngredientDTO Parse(const userver::formats::json::Value& json, userver::formats::parse::To<IngredientDTO>) {
    IngredientDTO ingredient;
    ingredient.name = json["name"].As<std::string>();
    ingredient.is_organic = json["is_organic"].As<bool>();
    ingredient.last_updated = json["last_updated"].As<std::chrono::system_clock::time_point>();
    return ingredient;
}

userver::formats::json::Value
Serialize(const IngredientDTO& user, userver::formats::serialize::To<userver::formats::json::Value>) {
    userver::formats::json::ValueBuilder ans;
    ans["name"] = user.name;
    ans["is_organic"] = user.is_organic;
    ans["last_updated"] = user.last_updated;
    return ans.ExtractValue();
}

} // namespace foodgram::dto