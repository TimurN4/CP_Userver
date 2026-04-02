#include <handlers/users/users_reg.hpp>
#include <dto/user_reg.hpp>
#include <models/user.hpp>
#include <validators/validators.hpp>
#include <utils/random.hpp>

#include <foodgram/sql_queries.hpp>
#include <userver/formats/json/value_builder.hpp>
#include <userver/crypto/hash.hpp>

namespace foodgram::handlers::user::reg {

userver::formats::json::Value Handler::HandleRequestJsonThrow(
    const userver::server::http::HttpRequest& request,
    const userver::formats::json::Value& request_json,
    userver::server::request::RequestContext& context
) const {
    auto user_reg_dto = request_json["user"].As<dto::UserRegistrationDTO>(); // тут работает Parse(парсит json в struct)
    userver::formats::json::ValueBuilder ans;
    // сам ловит исключение и сам же генерирует ответ, аналогично если это исклббчение в транзакции(userver сам сделает roollback)
    foodgram::validators::validate(user_reg_dto);
    // нужно если ты хочешь сформировать человекочитаемый ответ
    // try
    // {
    //     foodgram::validators::validate(user_reg_dto);
    // } 
    // catch(const utils::ValidationException& err) {
    //     request.SetResponseStatus(userver::server::http::HttpStatus::kUnprocessableEntity);
    //     return err.GetDetails();
    // }
    
    
    auto salt = foodgram::utils::GenerateSalt();
    auto password_hash = userver::crypto::hash::Sha256(user_reg_dto.password + salt);
    try
    {
        auto transaction = GetPg().Begin(
            "create new user",
            userver::storages::postgres::ClusterHostType::kMaster,
            userver::storages::postgres::Transaction::RW
        );
        
        try
        {
            auto res = transaction.Execute(
                sql::kUserReg,
                user_reg_dto.user_name,
                user_reg_dto.email,
                password_hash,
                salt
            );
            ans["user"]["status"] = "Your new profile has been created";
            transaction.Commit();
        }
        catch(const std::exception& err)
        {
            request.SetResponseStatus(userver::server::http::HttpStatus::kInternalServerError);
            ans["user"]["error"] = err.what();
            return ans.ExtractValue();
        }
    }
    catch(const userver::storages::postgres::ClusterUnavailable& err)
    {
        request.SetResponseStatus(userver::server::http::HttpStatus::kInternalServerError);
        ans["user"]["error"] = err.what();
        return ans.ExtractValue();
    }
    

    return ans.ExtractValue();
}

} // end namespace foodgram::handlers::user::get