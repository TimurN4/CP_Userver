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

struct IngredientDTO final {

    std::string name;
    bool is_organic;
    std::chrono::system_clock::time_point last_updated;

    // когда мы получили результат из execute(скажем какой то select a, b, c), то этот результат мапится на нащ тип IngredientDTO
    
    auto Introspect() { return std::tie(name, is_organic, last_updated); } 
};

// инструкция как распарсить json в struct
// auto user_reg_dto = request_json["user"].As<dto::UserRegistrationDTO>(); // тут работает Parse(парсит json в struct)
IngredientDTO Parse(const userver::formats::json::Value& json, userver::formats::parse::To<IngredientDTO>);

// как сериализовать struct в json
userver::formats::json::Value
Serialize(const IngredientDTO& user, userver::formats::serialize::To<userver::formats::json::Value>);

} // namespace foodgram::dto