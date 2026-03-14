#include "system/StatusModel.hpp"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

namespace app::system {

std::string StatusModel::systemMode() const {
    return "Modo: Academico";
}

std::string StatusModel::quickInfo() const {
    return "UI Shell LVGL 9";
}

std::string StatusModel::clockText() const {
    const auto now = std::chrono::system_clock::now();
    const std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::tm localTime {};
#if defined(_WIN32)
    localtime_s(&localTime, &t);
#else
    localtime_r(&t, &localTime);
#endif
    std::ostringstream oss;
    oss << std::put_time(&localTime, "%d/%m %H:%M");
    return oss.str();
}

} // namespace app::system
