#include "admin_menu.h"

void adminMenu(std::vector<Role>& roles) {
    auto users = loadUsers("users.txt");
    int choice;

    do {
        std::cout << "\n1. Добавить пользователя"
                  << "\n2. Редактировать пользователя"
                  << "\n3. Включить/отключить пользователя"
                  << "\n4. Показать пользователей"
                  << "\n5. Создать новую роль"
                  << "\n0. Выход\n";

        std::cin >> choice;

        switch (choice) {
            case 1: addUser(users); break;
            case 2: editUser(users, roles); break;
            case 3: toggleUser(users); break;
            case 4: showUsers(users); break;
            case 5: createNewRole(roles); break;
        }
    } while (choice != 0);

    saveUsers("users.txt", users);

}