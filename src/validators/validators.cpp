#include <validators/validators.hpp>

#include <validators/user.hpp>
#include <validators/recipe.hpp>
#include <utils/error.hpp>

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

void validate(const ::foodgram::dto::UserUpdateDTO& user) {
    if(user.email != std::nullopt && !user::ValidateEmailDTO(*user.email)) {
        throw foodgram::utils::ValidationException("email", "email is too short");
    }

    if(user.email != std::nullopt && !user::ValidateNameDTO(*user.user_name)) {
        throw foodgram::utils::ValidationException("user_name", "name is too short");
    }

    if(user.email != std::nullopt && !user::ValidatePasswordDTO(*user.password)) { 
        throw foodgram::utils::ValidationException("password", "password is too short");
    }
}

void validate(const foodgram::dto::RecipeCreateDTO& recipe) {
    if(!recipe::ValidateNameDTO(recipe.name)) {
        throw foodgram::utils::ValidationException("recipe_name", "recipe_name is too short");
    }

    if(!recipe::ValidateDescriptionDTO(recipe.description)) {
        throw foodgram::utils::ValidationException("description", "description is too short");
    }

    if(recipe.ingredients.empty()) {
        throw foodgram::utils::ValidationException("ingredietns", "cannot create recipe without any ingredients");
    }

    if(recipe.amounts.empty()) {
        throw foodgram::utils::ValidationException("amounts", "cannot create reecipe without any amounts");
    }

    if(recipe.amounts.size() != recipe.ingredients.size()) {
        throw foodgram::utils::ValidationException("amounts and ingredients", "each ingredient must contain its amount(count of recipes must equal count of amounts)");
    }
}

void validate(const foodgram::dto::RecipeUpdateDTO& recipe) {
    if(recipe.name != std::nullopt && !recipe::ValidateNameDTO(*recipe.name)) {
        throw foodgram::utils::ValidationException("recipe_name", "recipe_name is too short");
    }

    if(recipe.description != std::nullopt && !recipe::ValidateDescriptionDTO(*recipe.description)) {
        throw foodgram::utils::ValidationException("description", "description is too short");
    }

    if(recipe.ingredients && recipe.amounts) {
        if(recipe.ingredients.value().size() != recipe.amounts.value().size()) {
            throw foodgram::utils::ValidationException("amounts and ingredients", "each ingredient must contain its amount(count of recipes must equal count of amounts)");
        }
    } else {
        if(recipe.amounts || recipe.ingredients) {
            throw foodgram::utils::ValidationException("amounts and ingredients", "each ingredient must contain its amount(count of recipes must equal count of amounts)");
        }
    }
}

} // end namespace foodgram::validators