#pragma once

#include <cstdint>

namespace app::config {

struct Layout {
    static constexpr int16_t topBarHeight = 44;
    static constexpr int16_t bottomBarHeight = 34;
    static constexpr int16_t menuWidth = 148;
    static constexpr int16_t submenuWidth = 178;
    static constexpr int16_t panelRadius = 10;
    static constexpr int16_t defaultPadding = 8;
    static constexpr int16_t touchButtonHeight = 40;
};

} // namespace app::config
