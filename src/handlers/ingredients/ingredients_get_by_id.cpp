#include <handlers/ingredients/ingredients_get_by_id.hpp>

namespace foodgram::handlers::ingredients::get::id {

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
            sql::kIngredientsGetById,
            std::stoi(request.GetPathArg("id"))
        );
        
        ans["ingredient"] = query_result.AsSingleRow<foodgram::dto::IngredientDTO>(userver::storages::postgres::kRowTag);
    }
    catch(const std::exception& e)
    {   
        request.SetResponseStatus(userver::server::http::HttpStatus::kInternalServerError);
        ans["err"] = e.what();
    }

    return ans.ExtractValue();
}


} // endnamespace foodgram::handlers::ingredients::get::id