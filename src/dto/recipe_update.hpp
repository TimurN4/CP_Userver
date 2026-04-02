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

struct RecipeUpdateDTO final {

    std::optional<std::vector<std::string>> ingredients;
    std::optional<std::vector<std::int32_t>> amounts;
    std::optional<std::string> name;
    std::optional<std::string> description;


    //auto Introspect() { return std::tie(name, is_organic, last_updated); }
};

RecipeUpdateDTO Parse(const userver::formats::json::Value& json, userver::formats::parse::To<RecipeUpdateDTO>);

userver::formats::json::Value
Serialize(const RecipeUpdateDTO& recipe, userver::formats::serialize::To<userver::formats::json::Value>);

} // namespace foodgram::dto