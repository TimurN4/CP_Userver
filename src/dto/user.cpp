#include <dto/user.hpp>

namespace foodgram::dto {

UserDTO Parse(const userver::formats::json::Value& json, userver::formats::parse::To<UserDTO>) {
    UserDTO user;
    user.user_id = json["user_id"].As<std::int32_t>();
    user.user_name = json["user_name"].As<std::string>();
    user.bio = json["bio"].As<std::string>();
    return user;
}

userver::formats::json::Value
Serialize(const UserDTO& user, userver::formats::serialize::To<userver::formats::json::Value>) {
    userver::formats::json::ValueBuilder ans;
    ans["user_id"] = user.user_id;
    ans["user_name"] = user.user_name;
    ans["bio"] = user.bio;
    return ans.ExtractValue();
}

} // namespace foodgram::dto