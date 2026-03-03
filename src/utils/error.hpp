#pragma once

#include <userver/formats/json/value_builder.hpp>
#include <userver/server/handlers/exceptions.hpp>

#include <utils/make_error.hpp>

namespace foodgram::utils {

class ValidationException : public userver::server::handlers::ExceptionWithCode<userver::server::handlers::HandlerErrorCode::kClientError> {
public: 
    ValidationException(std::string_view field_name, std::string_view message) : 
        BaseType(MakeError(field_name, message)) {}

    explicit ValidationException(userver::formats::json::Value&& json) : 
        BaseType(std::move(json)) {}
    
    
};

} // end namespace foodgram::utils