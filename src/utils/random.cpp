#include <utils/random.hpp>
#include <userver/utils/rand.hpp>

namespace foodgram::utils {

std::string GenerateSalt() {
    const int SaltLength = 32;
    std::string salt = "";
    for(int i = 0; i < SaltLength; ++i) {
        salt += userver::utils::RandRange(32, 126);
    }
    return salt;
}

} // end namespace foodgram::utels