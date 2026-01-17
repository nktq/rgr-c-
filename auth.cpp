#include "auth.h"
#include "utils.h"
#include <fstream>
#include <sstream>
#include <iostream>

bool authenticate(User& currentUser) {

    std::string login, password;
    std::cout << "Логин: ";
    std::cin >> login;
    std::cout << "Пароль: ";
    std::cin >> password;

    size_t hash = hashPassword(password);
    std::ifstream file("users.txt");

    if (!file.is_open()) {
        std::cout << "Ошибка открытия users.txt\n";
        return false;
    }

    std::string line;
    while (getline(file, line)) {
        std::stringstream ss(line);
        std::string username, hashStr, role, activeStr;

        getline(ss, username, '|');
        getline(ss, hashStr, '|');
        getline(ss, role, '|');
        getline(ss, activeStr, '|');

        if (username == login && std::stoull(hashStr) == hash && activeStr == "1") {
            currentUser.username = username;
            currentUser.passwordHash = hash;
            currentUser.active = true;
            currentUser.roleName = role;
            return true;
        }
    }
    return false;
}