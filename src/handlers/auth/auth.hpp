#pragma once

#include <userver/server/handlers/auth/auth_checker_factory.hpp>
#include <userver/storages/postgres/cluster.hpp>
#include <userver/storages/postgres/postgres_fwd.hpp>
#include <userver/components/component_fwd.hpp>




namespace foodgram::handlers::auth {

class CheckerFactory final : public userver::server::handlers::auth::AuthCheckerFactoryBase {
public:
    static constexpr std::string_view kAuthType = "bearer";

    explicit CheckerFactory(const userver::components::ComponentContext& component_context);

    userver::server::handlers::auth::AuthCheckerBasePtr
    MakeAuthChecker(const userver::server::handlers::auth::HandlerAuthConfig& auth_config) const override;
private:
    userver::storages::postgres::ClusterPtr pg_cluster_;
    //cache 
};

} // end namespace foodgram::handlers::auth