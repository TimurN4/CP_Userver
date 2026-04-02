#pragma once

#include <string>

namespace foodgram::validators::recipe {

bool ValidateNameDTO(const std::string& name); 

bool ValidateDescriptionDTO(const std::string& description);

} // end namespace foodgram::validators