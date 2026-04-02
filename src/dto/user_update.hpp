#pragma once

#include <string>
#include <tuple>

#include <userver/formats/json/value.hpp>
#include <userver/formats/json/value_builder.hpp>
#include <userver/storages/postgres/io/io_fwd.hpp>
#include <userver/storages/postgres/io/pg_types.hpp>
#include <userver/storages/postgres/io/chrono.hpp>

namespace foodgram::dto {

struct UserUpdateDTO final {
    std::optional<std::string> user_name;
    std::optional<std::string> bio;
    std::optional<std::string> email;
    std::optional<std::string> password;

    auto Introspect() { return std::tie(user_name, bio, email, password); }
};

UserUpdateDTO Parse(const userver::formats::json::Value& json, userver::formats::parse::To<UserUpdateDTO>);

userver::formats::json::Value
Serialize(const UserUpdateDTO& user, userver::formats::serialize::To<userver::formats::json::Value>);

} // namespace foodgram::dto