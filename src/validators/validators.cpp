#include <validators/validators.hpp>

namespace foodgram::validators {

void validate(const ::foodgram::dto::UserRegistrationDTO& user) {
    if(!user::ValidateEmailDTO(user.email)) {
        throw foodgram::utils::ValidationException("email", "email is too short");
    }

    if(!user::ValidateNameDTO(user.user_name)) {
        throw foodgram::utils::ValidationException("user_name", "name is too short");
    }

    if(!user::ValidatePasswordDTO(user.password)) { 
        throw foodgram::utils::ValidationException("password", "password is too short");
    }
    
}



} // end namespace foodgram::validators