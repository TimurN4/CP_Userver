#include <handlers/subscription/get_users_subs.hpp>
#include <dto/subscription.hpp>

namespace foodgram::handlers::subscriptions::get {

userver::formats::json::Value Handler::HandleRequestJsonThrow(
    const userver::server::http::HttpRequest& request,
    const userver::formats::json::Value& request_json,
    userver::server::request::RequestContext& context
) const {
    userver::formats::json::ValueBuilder ans;

    try
    {
        auto query_result = GetPg().Execute(
            userver::storages::postgres::ClusterHostType::kSlave,
            sql::kGetUsersSubs,
            std::stoi(request.GetPathArg("id"))
        );

        auto subs = query_result.AsContainer<std::vector<foodgram::dto::SubscriptionDTO>>(userver::storages::postgres::kRowTag);
        auto res = ans["subscriptions"];
        if(subs.empty()) {
            res = "User doesnt follow anyone";
        } else {
            for(const auto& sub : subs) {
                res.PushBack(sub);
            }
        }
    }
    catch(const std::exception& e)
    {
        request.SetResponseStatus(userver::server::http::HttpStatus::kInternalServerError);
        ans["err"] = e.what();
    }
    
    return ans.ExtractValue();
}

} // endnamespace foodgram::handlers::subscriptions::get