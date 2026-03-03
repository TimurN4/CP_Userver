#include <string>
#include <regex>

namespace foodgram::validators::user {

bool ValidateNameDTO(const std::string& name); 

bool ValidateEmailDTO(const std::string& email);

bool ValidatePasswordDTO(const std::string& password);

} // end namespace foodgram::validators