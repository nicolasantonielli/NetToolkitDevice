#include "theme/Theme.hpp"

namespace app::theme {

lv_color_t Theme::background() { return lv_color_hex(0x0B1020); }
lv_color_t Theme::surface() { return lv_color_hex(0x151D33); }
lv_color_t Theme::surfaceAlt() { return lv_color_hex(0x1A2645); }
lv_color_t Theme::accent() { return lv_color_hex(0x2E90FA); }
lv_color_t Theme::textPrimary() { return lv_color_hex(0xF4F7FF); }
lv_color_t Theme::textSecondary() { return lv_color_hex(0xA7B4D6); }
lv_color_t Theme::success() { return lv_color_hex(0x24B47E); }

} // namespace app::theme
