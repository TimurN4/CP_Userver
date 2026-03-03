#include "user.hpp"
#include <jwt/jwt.hpp>

#include <userver/formats/serialize/common_containers.hpp>

namespace foodgram::models {

userver::formats::json::Value
Serialize(const User& user, userver::formats::serialize::To<userver::formats::json::Value>);

}// end namespace foodgram::models