#pragma once

#include <handlers/handler_base.hpp>

namespace foodgram::handlers::recipe::update {

class Handler : public Handler_base {
public:
    static constexpr std::string_view kName = "handler-update-recipe";

    using Handler_base::Handler_base;

    userver::formats::json::Value HandleRequestJsonThrow(
        const userver::server::http::HttpRequest& request,
        const userver::formats::json::Value& request_json,
        userver::server::request::RequestContext& context
    ) const override;
};

} // end namespace foodgram::handlers::recipe::update