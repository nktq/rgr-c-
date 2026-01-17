#include "user.h"

bool User::hadPermission(Permission p, const std::vector<Role> &roles) const {

    for (const auto &role : roles) {
        if (role.name == roleName) {
            for (auto perm : role.permissions)
                if (perm == p)
                    return true;
        }
    }
    return false;
}
