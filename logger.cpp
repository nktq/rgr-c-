#include "logger.h"
#include <fstream>
#include <ctime>

void logAction(const std::string& user, const std::string& action, const std::string& file) {
    std::ofstream log("log.txt", std::ios::app);
    time_t now = time(nullptr);
    tm* ltm = localtime(&now);

    log << 1900 + ltm->tm_year << "-"
        << 1 + ltm->tm_mon << "-"
        << ltm->tm_mday << " "
        << ltm->tm_hour << ":"
        << ltm->tm_min << " "
        << user << " "
        << action << " "
        << file << "\n";
}

