#pragma once
#include <string>

class TimeUtils {
public:
    static std::string getCurrentTimeStr();
    static bool compareDates(const std::string& d1, const std::string& d2);
};
