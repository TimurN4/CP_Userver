#include <handlers/auth/auth.hpp>
#include <utils/jwt.hpp>

#include <userver/components/component_config.hpp>
#include <userver/components/component_context.hpp>
#include <userver/storages/postgres/component.hpp>
#include <userver/server/http/http_request.hpp>
#include <userver/http/common_headers.hpp>
#include <foodgram/sql_queries.hpp>

#include <fstream>

namespace foodgram::handlers::auth {

class AuthCheckerBearer final : public userver::server::handlers::auth::AuthCheckerBase {
public: 
    using AuthCheckResult = userver::server::handlers::auth::AuthCheckResult;

    AuthCheckerBearer(userver::storages::postgres::ClusterPtr pg_cluster, bool is_required);

    [[nodiscard]] AuthCheckResult CheckAuth(
        const userver::server::http::HttpRequest& request,
        userver::server::request::RequestContext& request_context
    ) const override;

    [[nodiscard]] bool SupportsUserAuth() const noexcept override { return true; }

private:
    userver::storages::postgres::ClusterPtr pg_cluster_;
    const bool is_required_;
};

AuthCheckerBearer::AuthCheckerBearer(userver::storages::postgres::ClusterPtr pg_cluster, bool is_required) 
: pg_cluster_(std::move(pg_cluster)), is_required_(is_required) {}

[[nodiscard]] AuthCheckerBearer::AuthCheckResult AuthCheckerBearer::CheckAuth(
    const userver::server::http::HttpRequest& request,
    userver::server::request::RequestContext& request_context
) const {
    const auto& auth_value = request.GetHeader(userver::http::headers::kAuthorization);
    // std::ofstream out("tmp.txt");
    // out << auth_value << std::endl;
    if(auth_value.empty()) {
        if(!is_required_) {
            request_context.SetData("id", std::optional<std::int32_t>(std::nullopt));
            return {};
        } else {
            return AuthCheckResult{
                AuthCheckResult::Status::kTokenNotFound,
                "authorization header was not found",
                "Authorization header shoud have token header. Try to login",
                userver::server::handlers::HandlerErrorCode::kUnauthorized
            };
        }
    }

    const auto sep_pos = auth_value.find(' ');
    if(sep_pos == std::string::npos || std::string_view{auth_value.data(), sep_pos} != "Bearer") {
        return AuthCheckResult{
            AuthCheckResult::Status::kTokenNotFound,
            "wrong format of header value",
            "Authorization token was not found. The format should be \'Bearer\' <your_token>",
            userver::server::handlers::HandlerErrorCode::kUnauthorized
        };
    }

    std::string_view token{auth_value.c_str() + sep_pos + 1};
    //out << token << std::endl;
    jwt::jwt_payload payload;
    try
    {
        payload = ::foodgram::utils::DecodeJWT(token);
    }
    catch(const std::exception& e)
    {
        return AuthCheckResult{
            AuthCheckResult::Status::kInvalidToken,
            "invalid token",
            "invalid token",
            userver::server::handlers::HandlerErrorCode::kUnauthorized
        };
    }
    auto id = payload.get_claim_value<std::int32_t>("id");
    pg_cluster_->Execute(userver::storages::postgres::ClusterHostType::kSlave, sql::kUserGetFullInfoById, id);
    request_context.SetData("id", id);
    return {};
}


CheckerFactory::CheckerFactory(const userver::components::ComponentContext& component_context) 
: pg_cluster_(component_context.FindComponent<userver::components::Postgres>("postgres-db-1").GetCluster()) {}

userver::server::handlers::auth::AuthCheckerBasePtr
CheckerFactory::MakeAuthChecker(const userver::server::handlers::auth::HandlerAuthConfig& auth_config) const {
    return std::make_shared<AuthCheckerBearer>(pg_cluster_, auth_config["required"].As<bool>(false));
}

} // end namepsace foodgram::handlers::auth