#include <userver/clients/http/component.hpp>
#include <userver/components/minimal_server_component_list.hpp>
#include <userver/congestion_control/component.hpp>
#include <userver/server/handlers/ping.hpp>
#include <userver/server/handlers/tests_control.hpp>
#include <userver/testsuite/testsuite_support.hpp>
#include <userver/ugrpc/client/client_factory_component.hpp>
#include <userver/ugrpc/client/component_list.hpp>
#include <userver/ugrpc/server/component_list.hpp>
#include <userver/utils/daemon_run.hpp>
#include <userver/server/handlers/auth/auth_checker_factory.hpp>

// My includes 
#include <userver/storages/postgres/component.hpp>
#include <userver/clients/dns/component.hpp>


// #include <hello.hpp>
// #include "hello_client.hpp"

#include <utils/my_jwt_wrapper.hpp>
#include <handlers/auth/auth.hpp>
#include <handlers/users/users_reg.hpp>
#include <handlers/users/users_login.hpp>
#include <handlers/users/users_get.hpp>
#include <handlers/users/users_delete.hpp>
#include <handlers/users/users_update.hpp>

#include <handlers/ingredients/ingredients_get.hpp>
#include <handlers/ingredients/ingredients_get_by_id.hpp>

#include <handlers/subscription/get_users_subs.hpp>
#include <handlers/subscription/subscribe.hpp>
#include <handlers/subscription/unsubscribe.hpp>

#include <handlers/recipes/recipes_create.hpp>
#include <handlers/recipes/recipes_get_by_id.hpp>
#include <handlers/recipes/recipes_delete.hpp>
#include <handlers/recipes/recipes_update.hpp>

int main(int argc, char* argv[]) {
  // auth middleware
  userver::server::handlers::auth::RegisterAuthCheckerFactory<foodgram::handlers::auth::CheckerFactory>();
  // working components
  auto component_list =
      userver::components::MinimalServerComponentList()
          // .AppendComponentList(userver::ugrpc::server::MinimalComponentList())
          // .AppendComponentList(userver::ugrpc::client::MinimalComponentList())
          // .Append<userver::congestion_control::Component>()
          // .Append<userver::ugrpc::client::ClientFactoryComponent>()
          .Append<userver::server::handlers::Ping>()
          .Append<userver::components::TestsuiteSupport>()
          .Append<userver::components::HttpClient>()
          .Append<userver::components::HttpClientCore>()
          .Append<userver::server::handlers::TestsControl>()
          .Append<userver::clients::dns::Component>();
  
  // my components
  component_list.Append<foodgram::handlers::user::reg::Handler>();
  component_list.Append<foodgram::handlers::user::login::Handler>();
  component_list.Append<foodgram::handlers::user::get::Handler>();
  component_list.Append<foodgram::handlers::user::del::Handler>();
  component_list.Append<foodgram::handlers::user::update::Handler>();

  component_list.Append<foodgram::handlers::ingredients::get::all::Handler>();
  component_list.Append<foodgram::handlers::ingredients::get::id::Handler>();

  component_list.Append<foodgram::handlers::subscriptions::get::Handler>();
  component_list.Append<foodgram::handlers::subscriptions::subscribe::Handler>();
  component_list.Append<foodgram::handlers::subscriptions::unsubscribe::Handler>();

  component_list.Append<foodgram::handlers::recipe::create::Handler>();
  component_list.Append<foodgram::handlers::recipe::get::id::Handler>();
  component_list.Append<foodgram::handlers::recipe::del::Handler>();
  component_list.Append<foodgram::handlers::recipe::update::Handler>();

  // database component
  component_list.Append<userver::components::Postgres>("postgres-db-1");
  // service_template::AppendHello(component_list);
  // service_template::AppendHelloClient(component_list);

  
  

  return userver::utils::DaemonMain(argc, argv, component_list);
}
