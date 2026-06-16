#include "TimeUtil.h"
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

std::string TimeUtil::now()
{
    const auto now = std::chrono::system_clock::now();
    std::time_t t =
        std::chrono::system_clock::to_time_t(now);

    std::tm tm{};
    #if defined(_WIN32)
        localtime_s(&tm, &t);
    #else
        localtime_r(&t, &tm);
    #endif

    std::ostringstream oss;

    oss << std::put_time(
        &tm,
        "%Y-%m-%d %H:%M:%S");

    return oss.str();
}