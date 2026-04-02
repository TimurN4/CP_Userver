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

struct RecipeCreateDTO final {

    std::string name;
    std::string description;
    std::vector<std::string> ingredients;
    std::vector<std::int32_t> amounts;


    //auto Introspect() { return std::tie(name, is_organic, last_updated); }
};

RecipeCreateDTO Parse(const userver::formats::json::Value& json, userver::formats::parse::To<RecipeCreateDTO>);

userver::formats::json::Value
Serialize(const RecipeCreateDTO& recipe, userver::formats::serialize::To<userver::formats::json::Value>);

} // namespace foodgram::dto