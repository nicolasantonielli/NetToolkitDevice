#pragma once

#include <iostream>
#include <string_view>

namespace app::logging {

class Logger {
public:
    static void info(std::string_view msg) {
        std::cout << "[INFO] " << msg << '\n';
    }

    static void warn(std::string_view msg) {
        std::cout << "[WARN] " << msg << '\n';
    }

    static void error(std::string_view msg) {
        std::cerr << "[ERROR] " << msg << '\n';
    }
};

} // namespace app::logging
