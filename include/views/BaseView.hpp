#pragma once

#include "lvgl.h"

#include <string_view>

namespace app::views {

class BaseView {
public:
    virtual ~BaseView() = default;

    virtual std::string_view title() const = 0;
    virtual void mount(lv_obj_t* parent) = 0;
};

} // namespace app::views
