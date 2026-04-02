#pragma once

#include <string>
#include <tuple>

#include <userver/formats/json/value.hpp>
#include <userver/formats/json/value_builder.hpp>
#include <userver/storages/postgres/io/io_fwd.hpp>
#include <userver/storages/postgres/io/pg_types.hpp>
#include <userver/storages/postgres/io/chrono.hpp>

namespace foodgram::dto {

struct UserDTO final {

    std::int32_t user_id;
    std::string user_name;
    std::string bio;

    auto Introspect() { return std::tie(user_id, user_name, bio); }
};

UserDTO Parse(const userver::formats::json::Value& json, userver::formats::parse::To<UserDTO>);

userver::formats::json::Value
Serialize(const UserDTO& user, userver::formats::serialize::To<userver::formats::json::Value>);

} // namespace foodgram::dto