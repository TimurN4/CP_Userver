#include <validators/user.hpp>
#include <regex>

namespace foodgram::validators::user {

bool ValidateNameDTO(const std::string& name) { 
    return name.size() >= 6; 
}

bool ValidateEmailDTO(const std::string& email) { 
    const std::regex pattern(R"(^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)");
    return std::regex_match(email, pattern);
}

bool ValidatePasswordDTO(const std::string& password) {
    return password.size() >= 6;
}

}