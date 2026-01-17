#ifndef RGRC_INCOME_H
#define RGRC_INCOME_H

#include <vector>
#include <string>

struct Income {
    int playerId;
    double yearlyIncome;
};

std::vector<Income> loadIncome(const std::string& filename);
void saveIncome(const std::string& filename, const std::vector<Income>& incomes);
std::vector<Income> filterIncomeByRange(
    const std::vector<Income>& incomes,
    double minIncome,
    double maxIncome);


#endif //RGRC_INCOME_H