#pragma once

#include <dto/user_reg.hpp>
#include <dto/user_update.hpp>
#include <dto/recipe_create.hpp>
#include <dto/recipe_update.hpp>

namespace foodgram::validators {

void validate(const foodgram::dto::UserRegistrationDTO& user);

void validate(const foodgram::dto::UserUpdateDTO& user);

void validate(const foodgram::dto::RecipeCreateDTO& recipe);

void validate(const foodgram::dto::RecipeUpdateDTO& recipe);


} // end namepspace foodgram::validators