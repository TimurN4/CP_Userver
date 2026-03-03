#pragma once

#include <handlers/handler_base.hpp>
#include <userver/storages/postgres/cluster.hpp>

namespace foodgram::handlers::user::login {

class Handler final : public Handler_base {
public:
    static constexpr std::string_view kName = "handler-user-login";

    using Handler_base::Handler_base;

    userver::formats::json::Value HandleRequestJsonThrow(
        const userver::server::http::HttpRequest& request,
        const userver::formats::json::Value& request_json,
        userver::server::request::RequestContext& context
    ) const override;
};

} // end namespace::handlers