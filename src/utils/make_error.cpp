#include <utils/make_error.hpp>

namespace foodgram::utils {
    
userver::formats::json::Value MakeError(std::string_view field_name, std::string_view message) {
    userver::formats::json::ValueBuilder ans;
    ans["errors"][std::string(field_name)] = std::string(message);
    return ans.ExtractValue();
}

} // end namespace foodgram::utils