#pragma once

#include <string>
#include <fmt/format.h>

#include <userver/server/handlers/http_handler_json_base.hpp>
#include <userver/storages/postgres/postgres_fwd.hpp>
#include <userver/components/component_fwd.hpp>
#include <foodgram/sql_queries.hpp>


//#include "maybe cache"

namespace foodgram::handlers {

class Handler_base : public userver::server::handlers::HttpHandlerJsonBase {
public:
    Handler_base(const userver::components::ComponentConfig& config, const userver::components::ComponentContext& component_context);

    //maybe some cache methods

    userver::storages::postgres::Cluster& GetPg() const noexcept;

private:
    userver::storages::postgres::ClusterPtr pg_cluster_;
    //maybe cache
};


} //end namespace foodgram::handlers
