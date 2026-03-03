#pragma once 

#pragma GCC diagnostic push
// Подавляем устаревшие функции OpenSSL
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
// Подавляем "проваливание" в switch-case (ваша новая ошибка)
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#include <jwt/jwt.hpp>
#pragma GCC diagnostic pop