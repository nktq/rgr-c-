#include "admin.h"

#include <filesystem>

#include "utils.h"
#include <fstream>
#include <iostream>
#include <sstream>

std::vector<User> loadUsers(const std::string &filename) {
    std::vector<User> users;
    std::ifstream file(filename);
    std::string line;

    while (getline(file, line)) {
        std::stringstream ss(line);
        User u;
        std::string hashStr, activeStr;

        getline(ss, u.username, '|');
        getline(ss, hashStr, '|');
        getline(ss, u.roleName, '|');
        getline(ss, activeStr, '|');

        u.passwordHash = std::stoull(hashStr);
        u.active = (activeStr == "1");

        users.push_back(u);
    }
    return users;
}

void saveUsers(const std::string& filename, const std::vector<User>& users) {
    std::ofstream file(filename);
    for (const auto& u : users) {
        file << u.username << "|"
        << u.passwordHash << "|"
        << u.roleName << "|"
        << u.active << "\n";
    }
}

void saveRoles(const std::string& filename, const std::vector<Role>& roles) {
    std::ofstream file(filename);
    for (auto& r : roles) {
        file << r.name << "|";
        for (size_t i = 0; i < r.permissions.size(); i++) {
            file << permissionToString(r.permissions[i]);
            if (i != r.permissions.size() - 1) {
                file << ",";
            }
        }
        file << "\n";
    }

    file.close();
    std::cout << "Роли успешно сохранены в файлы " << filename << "\n";
}


void addUser(std::vector<User>& users) {
    User u;
    std::string password;

    std::cout << "Логин: ";
    std::cin >> u.username;
    std::cout << "Пароль: ";
    std::cin >> password;
    std::cout << "Роль: ";
    std::cin >> u.roleName;

    u.passwordHash = hashPassword(password);
    u.active = true;

    users.push_back(u);
}

void toggleUser(std::vector<User>& users) {
    std::string name;
    std::cout << "Имя пользователя: ";
    std::cin >> name;

    for (auto& u : users) {
        if (u.username == name) {
            u.active = !u.active;
            std::cout << "Статус изменён\n";
            return;
        }

    }
    std::cout << "Пользователь не найден\n";
}

void showUsers(const std::vector<User>& users) {
    for (const auto& u : users) {
        std::cout << u.username << " | "
                  << u.roleName << " | "
                  << (u.active ? "Активен" : "Отключён")
                  << "\n";

    }
}

// void editUser(std::vector<User>& users) {
//     std::string name;
//     std::cout << "Введите имя пользователя: ";
//     std::cin >> name;
//
//     for (auto& u : users) {
//         if (u.username == name) {
//             std::cout << "Введите новую роль: ";
//             std::cin >> u.roleName;
//             std::cout << "Пользователь изменён\n";
//             return;
//         }
//     }
//
//     std::cout << "Пользователь не найден\n";
// }

void changeName(std::vector<User>& users, const std::string &name) {
    std::string newName;
    std::cout << "Введите новое имя пользователю: \n";
    std::cin >> newName;
    for (auto& u : users) {
        if (u.username == name) {
            u.username = newName;
        }
    }

}

void editRole(const std::string &name, std::vector<Role>& roles, std::vector<User>& users) {
    std::string newRole;

    for (auto& u : users) {

        if (u.username == name) {

            std::cout << "Введите новую роль: ";
            std::cin >> newRole;

            for (auto& r : roles) {
                if (r.name == newRole) {
                    u.roleName = newRole;
                    return;
                }
            }

            std::cout << "Пользователь изменён\n";

        }
    }
    std::cout << "Такой роли не существует\n";

}

// ReadBinary,
// WriteBinary,
// EditBinary,
// ReadText,
// WriteText,
// EditText

void printPermissions() {
    std::cout << "\nДоступные права:"
              << "\n1. ReadBinary"
              << "\n2. WriteBinary"
              << "\n3. EditBinary"
              << "\n4. ReadText"
              << "\n5. WriteText"
              << "\n6. EditText\n";
}

void createNewRole(std::vector<Role>& roles) {
    std::string newRole;
    std::cout << "Введите новую роль\n";
    std::cin >> newRole;
    for (auto& r : roles) {
        if (newRole == r.name) {
            std::cout << "Роль с таким названием уже существует\n";
            return;
        }
    }

    Role newRoleObj;
    newRoleObj.name = newRole;

    char addMore = 'y';
    while (addMore == 'y' || addMore == 'Y') {
        printPermissions();
        int permissionChoice;
        std::cout << "Выберите право для роли\n";
        std::cin >> permissionChoice;

        switch (permissionChoice) {
            case 1: newRoleObj.permissions.push_back(Permission::ReadBinary); break;
            case 2: newRoleObj.permissions.push_back(Permission::WriteBinary); break;
            case 3: newRoleObj.permissions.push_back(Permission::EditBinary); break;
            case 4: newRoleObj.permissions.push_back(Permission::ReadText); break;
            case 5: newRoleObj.permissions.push_back(Permission::WriteText); break;
            case 6: newRoleObj.permissions.push_back(Permission::EditText); break;
            default:
                std::cout << "Некорректный выбор\n";
                continue;
        }

        std::cout << "Хотите добавить еще право? (y/n): ";
        std::cin >> addMore;
    }

    roles.push_back(newRoleObj);
    saveRoles("roles.txt", roles);
    std::cout << "Роль " << newRole << " успешно добавлена с правами.\n";
}

// void editRole(const std::string &name, std::vector<Role>& roles, std::vector<User>& users) {
//     std::string newRole;
//     bool roleExists = false; // Флаг для проверки, существует ли роль
//
//     for (auto& u : users) {
//         if (u.username == name) {
//             std::cout << "Введите новую роль: ";
//             std::cin >> newRole;
//
//             // Ищем роль в списке
//             for (auto& r : roles) {
//                 if (r.name == newRole) {
//                     u.roleName = newRole;  // Меняем роль пользователя
//                     std::cout << "Пользователь изменён\n";
//                     roleExists = true;  // Роль найдена
//                     break;  // Выход из цикла после изменения
//                 }
//             }
//
//             if (!roleExists) {  // Если роль не найдена
//                 std::cout << "Такой роли не существует\n";
//             }
//
//             return;  // Возвращаемся после изменения роли, чтобы не обрабатывать других пользователей
//         }
//     }
//
//     // Если пользователь не найден
//     std::cout << "Пользователь не найден\n";
// }


void editUser(std::vector<User>& users, std::vector<Role>& roles) {
    std::string name;
    std::cout << "Введите имя пользователя: ";
    std::cin >> name;

    for (auto& u : users) {
        if (u.username == name) {

            int choice;

            do {
                std::cout << "\n1. Изменить имя пользователя"
                          << "\n2. Изменить роль пользователю"
                          << "\n0. Выход\n";

                std::cin >> choice;

                switch (choice) {
                    case 1: changeName(users, name); break;
                    case 2: editRole(name, roles, users); break;

                }

            } while (choice != 0);

            return;
        }
    }

    std::cout << "Пользователь не найден\n";
}




















