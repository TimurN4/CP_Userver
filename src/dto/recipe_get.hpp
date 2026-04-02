#pragma once

#include <string>
#include <tuple>
#include <chrono>
#include <vector>

#include <userver/formats/json/value.hpp>
#include <userver/formats/json/value_builder.hpp>
#include <userver/storages/postgres/io/io_fwd.hpp>
#include <userver/storages/postgres/io/pg_types.hpp>
#include <userver/storages/postgres/io/chrono.hpp>

namespace foodgram::dto {

struct RecipeGetDTO final {

    std::string author_name;
    std::string recipe_name;
    std::string description;
    std::vector<std::string> ingredients;
    std::vector<bool> is_organic;
    std::vector<std::int32_t> amounts;
    std::chrono::system_clock::time_point last_updated;


    //auto Introspect() { return std::tie(name, is_organic, last_updated); }
};

RecipeGetDTO Parse(const userver::formats::json::Value& json, userver::formats::parse::To<RecipeGetDTO>);

userver::formats::json::Value
Serialize(const RecipeGetDTO& recipe, userver::formats::serialize::To<userver::formats::json::Value>);

} // namespace foodgram::dto