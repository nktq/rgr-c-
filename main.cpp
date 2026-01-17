#include <iostream>
#include <vector>

#include "user.h"
#include "role.h"
#include "user_menu.h"
#include "admin_menu.h"
#include "auth.h"


int main() {
    std::vector<Role> roles = loadRoles("roles.txt");
    std::vector<User> users = loadUsers("users.txt");

    std::cout << "======== СИСТЕМА УПРАВЛЕНИЯ ПОЛЬЗОВАТЕЛЯМИ ========\n";

    User currentUser;
    if (!authenticate(currentUser)) {
        std::cout << "Ошибка авторизации\n";
        return 0;
    }

    if (!currentUser.active) {
        std::cout << "Пользователь отключен\n";
        return 0;
    }

    if (currentUser.roleName == "admin") {
        adminMenu(roles);
    } else {
        userMenu(currentUser, roles);
    }

    std::cout << "Завершение работы программы\n";

    return 0;
}
