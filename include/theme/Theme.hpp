#pragma once

#include "lvgl.h"

namespace app::theme {

class Theme {
public:
    static lv_color_t background();
    static lv_color_t surface();
    static lv_color_t surfaceAlt();
    static lv_color_t accent();
    static lv_color_t textPrimary();
    static lv_color_t textSecondary();
    static lv_color_t success();
};

} // namespace app::theme
