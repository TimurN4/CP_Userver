#include <dto/user_update.hpp>
#include <userver/formats/parse/common_containers.hpp>

namespace foodgram::dto {

UserUpdateDTO Parse(const userver::formats::json::Value& json, userver::formats::parse::To<UserUpdateDTO>) {
    UserUpdateDTO user; 
    user.user_name = json["user_name"].As<std::optional<std::string>>();
    user.bio = json["bio"].As<std::optional<std::string>>();
    user.email = json["email"].As<std::optional<std::string>>();
    user.password = json["password"].As<std::optional<std::string>>();
    return user;
}

// userver::formats::json::Value
// Serialize(const UserUpdateDTO& user, userver::formats::serialize::To<userver::formats::json::Value>) {

// }

} // namespace foodgram::dto