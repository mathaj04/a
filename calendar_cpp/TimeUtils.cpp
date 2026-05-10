#include "TimeUtils.h"
#include <chrono>
#include <iomanip>
#include <sstream>

#pragma warning(disable : 4996)

std::string TimeUtils::getCurrentTimeStr() {
    auto now = std::chrono::system_clock::now();
    std::time_t now_c = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss;
    ss << std::put_time(std::localtime(&now_c), "%Y-%m-%d %H:%M");
    return ss.str();
}

bool TimeUtils::compareDates(const std::string& d1, const std::string& d2) {
    return d1 < d2;
}
