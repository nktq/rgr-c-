#include "role.h"
#include <fstream>
#include <sstream>
#include <iostream>

Permission permissionFromString(const std::string& str) {
    if (str == "ReadBinary") return Permission::ReadBinary;
    if (str == "WriteBinary") return Permission::WriteBinary;
    if (str == "EditBinary") return Permission::EditBinary;
    if (str == "ReadText") return Permission::ReadText;
    if (str == "WriteText") return Permission::WriteText;
    if (str == "EditText") return Permission::EditText;

    throw std::runtime_error("Неизвестное право: " + str);
}

std::string permissionToString(Permission perm) {
    if (perm == Permission::ReadBinary) return "ReadBinary";
    if (perm == Permission::WriteBinary) return "WriteBinary";
    if (perm == Permission::EditBinary) return "EditBinary";
    if (perm == Permission::ReadText) return "ReadText";
    if (perm == Permission::WriteText) return "WriteText";
    if (perm == Permission::EditText) return "EditText";

    throw std::runtime_error("Неизвестное право");
}

std::vector<Role> loadRoles(const std::string& filename) {
    std::vector<Role> roles;
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cout << "Ошибка открытия " << filename << "\n";
        return roles;
    }

    std::string line;
    while (getline(file, line)) {
        std::stringstream ss(line);

        Role role;
        std::string permissionsStr;

        getline(ss, role.name, '|');
        getline(ss, permissionsStr);

        std::stringstream permStream(permissionsStr);
        std::string perm;

        while (getline(permStream, perm, ',')) {
            role.permissions.push_back(permissionFromString(perm));
        }
        roles.push_back(role);
    }

    return roles;
}
