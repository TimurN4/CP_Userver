#include "subscription.hpp"

#include <userver/formats/serialize/common_containers.hpp>

namespace foodgram::models {

userver::formats::json::Value
Serialize(const Subscription& sub, userver::formats::serialize::To<userver::formats::json::Value>);

} // end namespace::models