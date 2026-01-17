#ifndef RGRC_ROLE_H
#define RGRC_ROLE_H

#include <string>
#include <vector>

enum class Permission {
    ReadBinary,
    WriteBinary,
    EditBinary,
    ReadText,
    WriteText,
    EditText
};

struct Role {
    std::string name;
    std::vector<Permission> permissions;
};

std::vector<Role> loadRoles(const std::string& filename);

Permission permissionFromString(const std::string& str);
std::string permissionToString(Permission perm);

#endif //RGRC_ROLE_H