#pragma once

#include <string>
#include <tuple>

#include <userver/formats/json/value_builder.hpp>
#include <userver/storages/postgres/io/io_fwd.hpp>
#include <userver/storages/postgres/io/pg_types.hpp>
#include <userver/storages/postgres/io/chrono.hpp>

namespace foodgram::models {

using Timestamp = userver::storages::postgres::TimePointTz;
using TEXT = std::string;

struct Ingredient final {
    std::int32_t ingredient_id;
    std::string name;
    bool is_organic;
    TEXT description;
    Timestamp last_updated;

    auto Introspect() { return std::tie(ingredient_id, name, is_organic, description, last_updated); }
};

userver::formats::json::Value
Serialize(const Ingredient& ingredient, userver::formats::serialize::To<userver::formats::json::Value>);

} // end namespace foodgram::models

namespace userver::storages::postgres::io {

template<>
struct userver::storages::postgres::io::CppToUserPg<foodgram::models::Ingredient> {
    static constexpr DBTypeName postgres_name{"ingredient"};
};

} // end namespace userver::storages::postgres::io

