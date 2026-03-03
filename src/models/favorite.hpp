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

struct Favorite final {
    std::int32_t favorite_id;
    std::int32_t pk_user_id;
    std::int32_t pk_recipe_id;
    Timestamp last_updated;

    auto Introspect() { return std::tie(favorite_id, pk_user_id, pk_recipe_id, last_updated); }
};

userver::formats::json::Value
Serialize(const Favorite& favorite, userver::formats::serialize::To<userver::formats::json::Value>);

} // end namespace foodgram::models

namespace userver::storages::postgres::io {

template<>
struct userver::storages::postgres::io::CppToUserPg<foodgram::models::Favorite> {
    static constexpr DBTypeName postgres_name{"favorite"};
};

} // end namespace userver::storages::postgres::io

