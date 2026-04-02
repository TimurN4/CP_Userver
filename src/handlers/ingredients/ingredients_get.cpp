#include <handlers/ingredients/ingredients_get.hpp>

namespace foodgram::handlers::ingredients::get::all {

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
            sql::kIngredientsGet
        );
        auto users = query_result.AsContainer<std::vector<foodgram::dto::IngredientDTO>>(userver::storages::postgres::kRowTag);
        
        auto res = ans["ingredients"];
        if(users.empty()) {
            res = "No ingredients yet";
        } else {
            for(const auto& user : users) {
                res.PushBack(user);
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

} // endnamespace foodgram::handlers::ingredients