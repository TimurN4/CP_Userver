#include "user_reg.hpp"

#include <userver/formats/serialize/common_containers.hpp>

namespace foodgram::dto {

UserRegistrationDTO Parse(const userver::formats::json::Value& json, userver::formats::parse::To<UserRegistrationDTO>) {
    return UserRegistrationDTO{
        json["user_name"].As<std::string>(""),
        json["email"].As<std::string>(""),
        json["password"].As<std::string>(""),
    };
}

userver::formats::json::Value
Serialize(const UserRegistrationDTO& user, userver::formats::serialize::To<userver::formats::json::Value>) {
    userver::formats::json::ValueBuilder item;

    item["user_name"] = user.user_name;
    item["email"] = user.email;
    item["password"] = user.password;

    return item.ExtractValue();
}

} // end namespace foodgram::dto