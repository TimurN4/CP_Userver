#pragma once

#include <string>
#include <tuple>

#include <userver/formats/json/value_builder.hpp>
#include <userver/storages/postgres/io/io_fwd.hpp>
#include <userver/storages/postgres/io/pg_types.hpp>
#include <userver/storages/postgres/io/chrono.hpp>

namespace foodgram::models {

using Varchar = std::string;
using Text = std::string;
using Timestamp = userver::storages::postgres::TimePointTz;

struct Recipe final {
    std::int32_t recipe_id;
    std::int32_t fk_author_id;
    Varchar name;
    Text description;
    Timestamp last_updated;

    auto Introspect() { return std::tie(recipe_id, fk_author_id, name, description, last_updated); }
};

userver::formats::json::Value
Serialize(const Recipe& recipe, userver::formats::serialize::To<userver::formats::json::Value>);

} // end namespace foodgram::models

namespace userver::storages::postgres::io {

template<>
struct userver::storages::postgres::io::CppToUserPg<foodgram::models::Recipe> {
    static constexpr DBTypeName postgres_name{"recipes"};
};

} // end namespace userver::storages::postgres::io

