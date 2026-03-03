#include <utils/jwt.hpp>

namespace foodgram::utils {

std::string GenerateJWT(std::int32_t id) {
    auto now = std::chrono::system_clock::now();
    auto exp_time = std::chrono::duration_cast<std::chrono::seconds>(now.time_since_epoch()).count() + (24 + 60 * 60);
    jwt::jwt_object token{jwt::params::algorithm("HS256"), jwt::params::secret("leetcode")};
    token.add_claim("id", id);
    token.add_claim("exp", exp_time);
    return token.signature();
}

jwt::jwt_payload DecodeJWT(jwt::string_view jwt_signature) {
    auto decode_obj = jwt::decode(jwt_signature, jwt::params::algorithms({"HS256"}), jwt::params::secret("leetcode"), jwt::params::verify(true));
    return decode_obj.payload();
}


} // end namespace foodgram::utils