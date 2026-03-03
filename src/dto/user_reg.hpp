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

struct UserRegistrationDTO final {

    std::string user_name;
    std::string email;
    std::string password;

    auto Introspect() { return std::tie(user_name, email, password); }
};

UserRegistrationDTO Parse(const userver::formats::json::Value& json, userver::formats::parse::To<UserRegistrationDTO>);

userver::formats::json::Value
Serialize(const UserRegistrationDTO& user, userver::formats::serialize::To<userver::formats::json::Value>);

} // namespace foodgram::dto