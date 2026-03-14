#pragma once

#include "views/BaseView.hpp"

#include <string>

namespace app::views {

class PlaceholderView final : public BaseView {
public:
    PlaceholderView(std::string title, std::string subtitle, std::string body);

    std::string_view title() const override;
    void mount(lv_obj_t* parent) override;

private:
    std::string title_;
    std::string subtitle_;
    std::string body_;
};

} // namespace app::views
