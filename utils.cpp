#include "utils.h"
#include <functional>

size_t hashPassword(const std::string& password) {
    return std::hash<std::string>{}(password);
}