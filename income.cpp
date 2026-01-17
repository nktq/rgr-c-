#include "income.h"
#include <fstream>
#include <iostream>

std::vector<Income> loadIncome(const std::string& filename) {
    std::vector<Income> incomes;
    std::ifstream file(filename, std::ios::binary);

    if (!file.is_open()) {
        std::cout << "Не удалось открыть " << filename << "\n";
        return incomes;
    }

    Income inc;
    while (file.read(reinterpret_cast<char*>(&inc), sizeof(Income))) {
        incomes.push_back(inc);
    }

    return incomes;
}

void saveIncome(const std::string& filename, const std::vector<Income>& incomes) {
    std::ofstream file(filename, std::ios::binary);

    for (const auto& inc : incomes) {
        file.write(reinterpret_cast<const char*>(&inc), sizeof(Income));
    }
}

std::vector<Income> filterIncomeByRange(const std::vector<Income> &incomes, double minIncome, double maxIncome) {
    std::vector<Income> result;

    for (const auto& inc : incomes) {
        if (inc.yearlyIncome >= minIncome && inc.yearlyIncome <= maxIncome) {
            result.push_back(inc);
        }
    }

    return result;
}



