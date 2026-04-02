#include <handlers/subscription/unsubscribe.hpp>

namespace foodgram::handlers::subscriptions::unsubscribe {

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
            sql::kUnsubscribeUser,
            context.GetData<std::int32_t>("id"),
            std::stoi(request.GetPathArg("id"))
        );

        ans["result"] = "UnSubscribed";        
    }
    catch(const std::exception& e)
    {
        request.SetResponseStatus(userver::server::http::HttpStatus::kInternalServerError);
        ans["err"] = e.what();
    }
    
    return ans.ExtractValue();
}

} // endnamespace foodgram::handlers::subscriptions::unsubscribe