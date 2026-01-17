#include "player.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>


std::vector<Player> loadPlayers(const std::string& filename) {
    std::vector<Player> players;
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cout << "Не удалось открыть " << filename << "\n";
        return players;
    }

    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        Player p;
        std::string ratingStr, idStr;

        getline(ss, idStr, '|');
        getline(ss, p.fio, '|');
        getline(ss, p.team, '|');
        getline(ss, ratingStr, '|');

        p.id = std::stoi(idStr);
        p.rating = std::stod(ratingStr);

        players.push_back(p);
    }

    return players;
}

void savePlayers(const std::string& filename, const std::vector<Player>& players) {

    std::ofstream file(filename);

    for (const auto& p : players) {
        file << p.id << "|"
             << p.fio << "|"
             << p.team << "|"
             << p.rating << "\n";
    }
}

std::vector<Player> getPlayersByTeam(const std::vector<Player>& players, const std::string& team) {
    std::vector<Player> result;
    for (const auto& p : players) {
        if (p.team == team)
            result.push_back(p);
    }
    return result;

}

void sortPlayersByRating(std::vector<Player>& players, bool ascending) {
    std::sort(players.begin(), players.end(),
        [ascending](const Player& a, const Player& b) {
                return ascending ? a.rating < b.rating : a.rating > b.rating;
        });
}

std::map<std::string, std::vector<Player>> groupByTeam(const std::vector<Player>& players) {
    std::map<std::string, std::vector<Player>> groups;

    for (const auto& p : players)
        groups[p.team].push_back(p);

    return groups;
}













