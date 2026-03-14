#include "widgets/InfoCard.hpp"

#include "config/AppConfig.hpp"
#include "theme/Theme.hpp"

namespace app::widgets {

lv_obj_t* InfoCard::create(lv_obj_t* parent, std::string_view title, std::string_view subtitle, std::string_view body) {
    auto* card = lv_obj_create(parent);
    lv_obj_remove_style_all(card);
    lv_obj_set_style_bg_opa(card, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(card, theme::Theme::surfaceAlt(), 0);
    lv_obj_set_style_radius(card, config::Layout::panelRadius, 0);
    lv_obj_set_style_border_width(card, 1, 0);
    lv_obj_set_style_border_color(card, lv_color_hex(0x243353), 0);
    lv_obj_set_style_pad_all(card, 14, 0);
    lv_obj_set_size(card, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_layout(card, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(card, 6, 0);

    auto* titleLabel = lv_label_create(card);
    lv_label_set_text(titleLabel, title.data());
    lv_obj_set_style_text_color(titleLabel, theme::Theme::textPrimary(), 0);

    auto* subtitleLabel = lv_label_create(card);
    lv_label_set_text(subtitleLabel, subtitle.data());
    lv_obj_set_style_text_color(subtitleLabel, theme::Theme::accent(), 0);

    auto* bodyLabel = lv_label_create(card);
    lv_label_set_text(bodyLabel, body.data());
    lv_label_set_long_mode(bodyLabel, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(bodyLabel, lv_pct(100));
    lv_obj_set_style_text_color(bodyLabel, theme::Theme::textSecondary(), 0);

    return card;
}

} // namespace app::widgets
