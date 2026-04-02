#include <validators/recipe.hpp>
#include <regex>

namespace foodgram::validators::recipe {

bool ValidateNameDTO(const std::string& name) { 
    return name.size() >= 4; 
}

bool ValidateDescriptionDTO(const std::string& description) {
    return description.size() >= 4;
}

}