#include "handler_base.hpp"

#include <userver/components/component_config.hpp>
#include <userver/components/component_context.hpp>
#include <userver/storages/postgres/component.hpp>


namespace foodgram::handlers {

Handler_base::Handler_base(
    const userver::components::ComponentConfig& config, 
    const userver::components::ComponentContext& component_context
) 
    : HttpHandlerJsonBase(config, component_context),
      pg_cluster_(component_context.FindComponent<userver::components::Postgres>("postgres-db-1").GetCluster()) {}


userver::storages::postgres::Cluster& Handler_base::GetPg() const noexcept {
    return *pg_cluster_;
}

} // end namespace foodgram::handlers