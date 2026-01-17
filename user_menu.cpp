#include "user_menu.h"
#include <iostream>
#include <algorithm>
#include <set>


void printPlayers(const std::vector<Player>& players) {
    for (const auto& p : players) {
        std::cout << p.id << " | "
                  << p.fio << " | "
                  << p.team << " | "
                  << p.rating << "\n";
    }
}

std::map<std::string, std::vector<Income> > groupIncomeByTeam(const std::vector<Income> &incomes, const std::vector<Player> &players) {
    std::map<int, std::string> idToTeam;
    for (const auto& p : players)
        idToTeam[p.id] = p.team;

    std::map<std::string, std::vector<Income>> result;
    for (const auto& inc : incomes) {
        result[idToTeam[inc.playerId]].push_back(inc);
    }

    return result;
}

void userMenu(const User& currentUser, const std::vector<Role>& roles) {

    auto players = loadPlayers("players.txt");
    auto incomes = loadIncome("income.bin");

    int choice;

    do {
        std::cout << "=======МЕНЮ=======\n"
                  << "1. Игроки по команде\n"
                  << "2. Сортировка игроков по рейтингу\n"
                  << "3. Игроки по диапозону дохода (по командам)\n"
                  << "4. Справка\n"
                  << "0. Выход\n"
                  << "Выбор: ";
        std::cin >> choice;

        switch (choice) {

            case 1: {
                if (!currentUser.hadPermission(Permission::ReadText, roles)) {
                    std::cout << "Нет прав на чтение текстового файла\n";
                    break;
                }

                std::set<std::string> teams;
                for (const auto& p : players)
                    teams.insert(p.team);

                std::cout << "Доступные команды:\n";
                for (const auto& t: teams)
                    std::cout << "- " << t << "\n";

                std::string team;
                std::cout << "Введите команду: ";
                std::cin >> team;

                auto result = getPlayersByTeam(players, team);
                printPlayers(result);

                logAction(currentUser.username, "ReadTextFile", "players.txt");
                break;

            }
            case 2: {
                if (!currentUser.hadPermission(Permission::ReadBinary, roles)) {
                    std::cout << "Нет прав\n";
                    break;
                }

                int dir;
                std::cout << "1 - по возрастанию\n";
                std::cout << "2 - по убыванию\n";
                std::cin >> dir;

                auto sorted = players;
                sortPlayersByRating(sorted, dir == 1);

                auto grouped = groupByTeam(sorted);
                for (const auto& [team, vec] : grouped) {
                    std::cout << "\nКоманда: " << team << "\n";
                    printPlayers(vec);
                }

                logAction(currentUser.username, "SortPlayers", "players.txt");
                break;
            }
            case 3: {
                if (!currentUser.hadPermission(Permission::ReadBinary, roles)) {
                    std::cout << "Нет прав на чтение бинарного файла\n";
                    break;
                }

                double minI, maxI;
                std::cout << "Минимальный доход: ";
                std::cin >> minI;
                std::cout << "Максимальный доход: ";
                std::cin >> maxI;

                auto filtered = filterIncomeByRange(incomes, minI, maxI);
                auto grouped = groupIncomeByTeam(filtered, players);
                for (const auto& [team, vec] : grouped) {
                    std::cout << "\nКоманда: " << team << "\n";
                    for (const auto& inc : vec) {
                        std::cout << "ID игрока: "
                                  << inc.playerId
                                  << " | Доход: "
                                  << inc.yearlyIncome << "\n";
                    }
                }

                logAction(currentUser.username, "ReadBinaryFile", "income.bin");
                break;
            }
            case 4: {
                std::cout << "\nСправка:\n"
                "1. Просмотр игроков по команде\n"
                "2. Сортировка по рейтингу\n"
                "3. Фильтрация по доходу\n";
                break;

            }
            case 0:
                std::cout << "Выход...\n";
                break;

            default:
                std::cout << "Неверный пункт меню\n";

        }

    } while (choice != 0);

}






















