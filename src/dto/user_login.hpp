#pragma once

#include <string>
#include <tuple>

#include <userver/formats/json/value.hpp>
#include <userver/formats/json/value_builder.hpp>
#include <userver/storages/postgres/io/io_fwd.hpp>
#include <userver/storages/postgres/io/pg_types.hpp>
#include <userver/storages/postgres/io/chrono.hpp>

#include "models/user.hpp"

namespace foodgram::dto {

using UserId = std::int32_t;
using Varchar = std::string;
using Timestamp = userver::storages::postgres::TimePointTz;

struct UserLoginDTO final {

    std::string email;
    std::string password;

    auto Introspect() { return std::tie(email, password); }
};

UserLoginDTO Parse(const userver::formats::json::Value& json, userver::formats::parse::To<UserLoginDTO>);

userver::formats::json::Value
Serialize(const UserLoginDTO& user, userver::formats::serialize::To<userver::formats::json::Value>);

} // namespace foodgram::dto