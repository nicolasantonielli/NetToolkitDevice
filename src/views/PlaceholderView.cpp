#include "views/PlaceholderView.hpp"

#include "theme/Theme.hpp"
#include "widgets/InfoCard.hpp"

#include <utility>

namespace app::views {

PlaceholderView::PlaceholderView(std::string title, std::string subtitle, std::string body)
    : title_(std::move(title))
    , subtitle_(std::move(subtitle))
    , body_(std::move(body)) {}

std::string_view PlaceholderView::title() const {
    return title_;
}

void PlaceholderView::mount(lv_obj_t* parent) {
    lv_obj_set_layout(parent, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(parent, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(parent, 12, 0);
    lv_obj_set_style_pad_row(parent, 10, 0);

    widgets::InfoCard::create(parent, title_, subtitle_, body_);

    auto* progressCard = widgets::InfoCard::create(parent, "Estado de implementacion",
        "Placeholder navegable",
        "Esta vista forma parte del shell base. Aqui se conectara la logica real en etapas posteriores.");

    auto* badge = lv_label_create(progressCard);
    lv_label_set_text(badge, "Listo para integrar modulo");
    lv_obj_set_style_bg_color(badge, theme::Theme::success(), 0);
    lv_obj_set_style_bg_opa(badge, LV_OPA_COVER, 0);
    lv_obj_set_style_pad_hor(badge, 8, 0);
    lv_obj_set_style_pad_ver(badge, 3, 0);
    lv_obj_set_style_radius(badge, 8, 0);
    lv_obj_set_style_text_color(badge, lv_color_white(), 0);
}

} // namespace app::views
