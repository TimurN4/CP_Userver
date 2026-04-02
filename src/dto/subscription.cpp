#include <dto/subscription.hpp>

namespace foodgram::dto {

SubscriptionDTO Parse(const userver::formats::json::Value& json, userver::formats::parse::To<SubscriptionDTO>) {
    SubscriptionDTO sub;
    sub.author_id = json["author_id"].As<std::int32_t>();
    sub.author_name = json["author_name"].As<std::string>();
    sub.bio = json["bio"].As<std::string>();
    return sub;
}

userver::formats::json::Value
Serialize(const SubscriptionDTO& sub, userver::formats::serialize::To<userver::formats::json::Value>) {
    userver::formats::json::ValueBuilder ans;
    ans["author_id"] = sub.author_id;
    ans["author_name"] = sub.author_name;
    ans["bio"] = sub.bio;
    return ans.ExtractValue();
}

} // namespace foodgram::dto