#include <dto/user_login.hpp>
#include <utils/jwt.hpp>


namespace foodgram::dto {

UserLoginDTO Parse(const userver::formats::json::Value& json, userver::formats::parse::To<UserLoginDTO>) {
    return UserLoginDTO{
        json["user"]["email"].As<std::string>(),
        json["user"]["password"].As<std::string>()
    };
}

userver::formats::json::Value
Serialize(const UserLoginDTO& user, userver::formats::serialize::To<userver::formats::json::Value>) {
    userver::formats::json::ValueBuilder json;

    json["email"] = user.email;
    json["password"] = user.password;
    //json["token"] = foodgram::utils::GenerateJWT();

    return json.ExtractValue();
}

} // namespace foodgram::dto