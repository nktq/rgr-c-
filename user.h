#ifndef RGRC_USER_H
#define RGRC_USER_H
#include <string>
#include <vector>
#include "role.h"

struct User {
    std::string username;
    size_t passwordHash;
    std::string roleName;
    bool active;

    bool hadPermission(Permission p, const std::vector<Role>& roles) const;
};



#endif //RGRC_USER_H