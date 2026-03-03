#pragma once

#include <userver/formats/json/value_builder.hpp>
#include <string_view>

namespace foodgram::utils {
    
userver::formats::json::Value MakeError(std::string_view field_name, std::string_view message);

} // end namespace foodgram::utils