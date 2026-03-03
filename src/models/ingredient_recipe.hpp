#pragma once

#include <string>
#include <tuple>

#include <userver/formats/json/value_builder.hpp>
#include <userver/storages/postgres/io/io_fwd.hpp>
#include <userver/storages/postgres/io/pg_types.hpp>
#include <userver/storages/postgres/io/chrono.hpp>

namespace foodgram::models {

using VARCHAR = std::string;
using Timestamp = userver::storages::postgres::TimePointTz;

struct Ingredient_Recipe final {
    std::int32_t ingredient_recipe_id;
    std::int32_t recipe_id;
    std::int32_t ingredient_id;
    float amount;
    std::string measure_unit;
    Timestamp last_updated;

    auto Introspect() { return std::tie(ingredient_id, recipe_id, ingredient_id, amount, measure_unit, last_updated); }
};

userver::formats::json::Value
Serialize(const Ingredient_Recipe& ingredient_recipe, userver::formats::serialize::To<userver::formats::json::Value>);

} // end namespace foodgram::models

namespace userver::storages::postgres::io {

template<>
struct userver::storages::postgres::io::CppToUserPg<foodgram::models::Ingredient_Recipe> {
    static constexpr DBTypeName postgres_name{"ingredient_recipe"};
};

} // end namespace userver::storages::postgres::io

