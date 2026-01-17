#ifndef RGRC_PLAYER_H
#define RGRC_PLAYER_H

#include <string>
#include <vector>
#include <map>

struct Player {
    int id;
    std::string fio;
    std::string team;
    double rating;
};

std::vector<Player> loadPlayers(const std::string& filename);
void savePlayers(const std::string& filename, const std::vector<Player>& players);
std::vector<Player> getPlayersByTeam(const std::vector<Player>& players, const std::string& team);
void sortPlayersByRating(std::vector<Player>& players, bool ascending);
std::map<std::string, std::vector<Player>> groupByTeam(const std::vector<Player>& players);


#endif //RGRC_PLAYER_H