#ifndef RGRC_USER_MENU_H
#define RGRC_USER_MENU_H

#include <map>
#include <vector>
#include <string>
#include "user.h"
#include "role.h"
#include "player.h"
#include "income.h"
#include "logger.h"

std::map<std::string, std::vector<Income>> groupIncomeByTeam(
    const std::vector<Income>& incomes,
    const std::vector<Player>& players);

void userMenu(const User& currentUser, const std::vector<Role>& roles);

#endif //RGRC_USER_MENU_H