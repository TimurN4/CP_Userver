#pragma once 

#include <string>
#include <utils/my_jwt_wrapper.hpp>
#include <chrono>

namespace foodgram::utils {

std::string GenerateJWT(std::int32_t id);

jwt::jwt_payload DecodeJWT(std::string_view jwt_signature);


} // end namespace foodgram::utils