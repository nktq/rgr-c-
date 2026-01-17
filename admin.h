#ifndef RGRC_ADMIN_H
#define RGRC_ADMIN_H

#include <vector>
#include "user.h"

std::vector<User> loadUsers(const std::string& filename);
void saveUsers(const std::string& filename, const std::vector<User>& users);
void saveRoles(const std::string& filename, const std::vector<Role>& roles);
void addUser(std::vector<User>& users);
void editUser(std::vector<User>& users, std::vector<Role>& roles);
void toggleUser(std::vector<User>& users);
void showUsers(const std::vector<User>& users);
void changeName(std::vector<User>& users, const std::string &name);
void editRole(const std::string &name, std::vector<Role>& roles, std::vector<User>& users);
void printPermissions();
void createNewRole(std::vector<Role>& roles);

#endif //RGRC_ADMIN_H