#pragma once

#include <string>

namespace app::system {

class StatusModel {
public:
    [[nodiscard]] std::string systemMode() const;
    [[nodiscard]] std::string quickInfo() const;
    [[nodiscard]] std::string clockText() const;
};

} // namespace app::system
