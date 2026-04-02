#pragma once

#include <string>
#include <tuple>
#include <chrono>

#include <userver/formats/json/value.hpp>
#include <userver/formats/json/value_builder.hpp>
#include <userver/storages/postgres/io/io_fwd.hpp>
#include <userver/storages/postgres/io/pg_types.hpp>
#include <userver/storages/postgres/io/chrono.hpp>

namespace foodgram::dto {

struct SubscriptionDTO final {

    std::int32_t author_id;
    std::string author_name;
    std::string bio;

    auto Introspect() { return std::tie(author_id, author_name, bio); }
};

SubscriptionDTO Parse(const userver::formats::json::Value& json, userver::formats::parse::To<SubscriptionDTO>);

userver::formats::json::Value
Serialize(const SubscriptionDTO& sub, userver::formats::serialize::To<userver::formats::json::Value>);

} // namespace foodgram::dto