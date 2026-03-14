#pragma once

#include "lvgl.h"

#include <string_view>

namespace app::widgets {

class InfoCard {
public:
    static lv_obj_t* create(lv_obj_t* parent, std::string_view title, std::string_view subtitle, std::string_view body);
};

} // namespace app::widgets
