#pragma once

#include <string>
#include <tuple>

#include <userver/formats/json/value_builder.hpp>
#include <userver/storages/postgres/io/io_fwd.hpp>
#include <userver/storages/postgres/io/pg_types.hpp>
#include <userver/storages/postgres/io/chrono.hpp>

namespace foodgram::models {

using UserId = std::int32_t;
using Varchar = std::string;
using Timestamp = userver::storages::postgres::TimePointTz;

struct User final {
    UserId user_id;
    Varchar user_name;
    Varchar email;
    Varchar password;
    Timestamp last_update;
    bool is_super_user;

    auto Introspect() { return std::tie(user_id, user_name, email, password, last_update, is_super_user); }
};

userver::formats::json::Value
Serialize(const User& user, userver::formats::serialize::To<userver::formats::json::Value>);

} // namespace foodgram::models

namespace userver::storages::postgres::io {

template<>
struct storages::postgres::io::CppToUserPg<foodgram::models::User> {
    static constexpr DBTypeName postgres_name{"foodgram.users"};
};

} // namespace userver::storages::postgres::io