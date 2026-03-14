#include "ui/MainShell.hpp"

#include "config/AppConfig.hpp"
#include "navigation/Route.hpp"
#include "theme/Theme.hpp"
#include "views/ViewFactory.hpp"

#include <cstdint>
#include <string>

namespace app::ui {

namespace {

constexpr navigation::Section kMainSections[] {
    navigation::Section::Home,
    navigation::Section::IoT,
    navigation::Section::Network,
    navigation::Section::System,
    navigation::Section::Settings,
    navigation::Section::About,
};

} // namespace

MainShell::MainShell(navigation::Navigator& navigator)
    : navigator_(navigator) {
    navigator_.setRouteChangedCallback([this](navigation::Route route) {
        renderRoute(route);
    });
    navigator_.setSectionChangedCallback([this](navigation::Section) {
        rebuildSubmenu();
        updateTopSectionTitle();
    });
}

void MainShell::build(lv_obj_t* root) {
    root_ = root;
    lv_obj_set_style_bg_color(root_, theme::Theme::background(), 0);
    lv_obj_set_style_bg_opa(root_, LV_OPA_COVER, 0);
    lv_obj_set_layout(root_, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(root_, LV_FLEX_FLOW_COLUMN);

    buildTopBar(root_);
    buildMainContent(root_);
    buildBottomBar(root_);
    rebuildSubmenu();
    updateTopSectionTitle();
    updateBottomStatus();
}

void MainShell::renderRoute(navigation::Route route) {
    lv_obj_clean(viewContainer_);
    activeView_ = views::ViewFactory::create(route);
    activeView_->mount(viewContainer_);
    rebuildSubmenu();
    updateTopSectionTitle();
    updateBottomStatus();
}

void MainShell::onMainSectionClicked(lv_event_t* event) {
    auto* self = static_cast<MainShell*>(lv_event_get_user_data(event));
    if (!self) {
        return;
    }
    auto* button = lv_event_get_target(event);
    const auto raw = reinterpret_cast<std::uintptr_t>(lv_obj_get_user_data(button));
    const auto section = static_cast<navigation::Section>(raw);
    self->navigator_.selectSection(section);
}

void MainShell::onSubmenuClicked(lv_event_t* event) {
    auto* self = static_cast<MainShell*>(lv_event_get_user_data(event));
    if (!self) {
        return;
    }
    auto* button = lv_event_get_target(event);
    const auto raw = reinterpret_cast<std::uintptr_t>(lv_obj_get_user_data(button));
    const auto route = static_cast<navigation::Route>(raw);
    self->navigator_.navigateTo(route);
}

void MainShell::buildTopBar(lv_obj_t* parent) {
    topBar_ = lv_obj_create(parent);
    lv_obj_remove_style_all(topBar_);
    lv_obj_set_size(topBar_, lv_pct(100), config::Layout::topBarHeight);
    lv_obj_set_style_bg_color(topBar_, theme::Theme::surface(), 0);
    lv_obj_set_style_bg_opa(topBar_, LV_OPA_COVER, 0);
    lv_obj_set_style_pad_hor(topBar_, 12, 0);
    lv_obj_set_layout(topBar_, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(topBar_, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(topBar_, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    auto* appTitle = lv_label_create(topBar_);
    lv_label_set_text(appTitle, "Research Toolkit");
    lv_obj_set_style_text_color(appTitle, theme::Theme::textPrimary(), 0);

    currentSectionLabel_ = lv_label_create(topBar_);
    lv_label_set_text(currentSectionLabel_, "Inicio");
    lv_obj_set_style_text_color(currentSectionLabel_, theme::Theme::accent(), 0);

    auto* statusIndicator = lv_label_create(topBar_);
    lv_label_set_text(statusIndicator, "ARM / Touch");
    lv_obj_set_style_text_color(statusIndicator, theme::Theme::textSecondary(), 0);
}

void MainShell::buildMainContent(lv_obj_t* parent) {
    auto* content = lv_obj_create(parent);
    lv_obj_remove_style_all(content);
    lv_obj_set_width(content, lv_pct(100));
    lv_obj_set_flex_grow(content, 1);
    lv_obj_set_style_pad_all(content, 8, 0);
    lv_obj_set_layout(content, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(content, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_column(content, 8, 0);

    mainMenuPanel_ = lv_obj_create(content);
    lv_obj_set_size(mainMenuPanel_, config::Layout::menuWidth, lv_pct(100));
    lv_obj_set_style_bg_color(mainMenuPanel_, theme::Theme::surface(), 0);
    lv_obj_set_style_radius(mainMenuPanel_, config::Layout::panelRadius, 0);
    lv_obj_set_style_border_width(mainMenuPanel_, 0, 0);
    lv_obj_set_style_pad_all(mainMenuPanel_, 8, 0);
    lv_obj_set_layout(mainMenuPanel_, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(mainMenuPanel_, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(mainMenuPanel_, 6, 0);

    for (const auto section : kMainSections) {
        auto* button = lv_button_create(mainMenuPanel_);
        lv_obj_set_size(button, lv_pct(100), config::Layout::touchButtonHeight);
        lv_obj_set_style_radius(button, 8, 0);
        lv_obj_add_event_cb(button, onMainSectionClicked, LV_EVENT_CLICKED, this);
        lv_obj_set_style_bg_color(button, theme::Theme::surfaceAlt(), 0);
        lv_obj_set_style_bg_opa(button, LV_OPA_COVER, 0);
        lv_obj_set_user_data(button, reinterpret_cast<void*>(static_cast<std::uintptr_t>(section)));

        auto* label = lv_label_create(button);
        lv_label_set_text(label, navigation::sectionLabel(section).data());
        lv_obj_center(label);
        setButtonStyle(button, section == navigator_.currentSection());
    }

    submenuPanel_ = lv_obj_create(content);
    lv_obj_set_size(submenuPanel_, config::Layout::submenuWidth, lv_pct(100));
    lv_obj_set_style_bg_color(submenuPanel_, theme::Theme::surface(), 0);
    lv_obj_set_style_radius(submenuPanel_, config::Layout::panelRadius, 0);
    lv_obj_set_style_border_width(submenuPanel_, 0, 0);
    lv_obj_set_style_pad_all(submenuPanel_, 8, 0);
    lv_obj_set_layout(submenuPanel_, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(submenuPanel_, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(submenuPanel_, 6, 0);

    viewContainer_ = lv_obj_create(content);
    lv_obj_set_flex_grow(viewContainer_, 1);
    lv_obj_set_height(viewContainer_, lv_pct(100));
    lv_obj_set_style_bg_color(viewContainer_, theme::Theme::surface(), 0);
    lv_obj_set_style_radius(viewContainer_, config::Layout::panelRadius, 0);
    lv_obj_set_style_border_width(viewContainer_, 0, 0);
    lv_obj_set_style_pad_all(viewContainer_, 0, 0);
}

void MainShell::buildBottomBar(lv_obj_t* parent) {
    bottomBar_ = lv_obj_create(parent);
    lv_obj_remove_style_all(bottomBar_);
    lv_obj_set_size(bottomBar_, lv_pct(100), config::Layout::bottomBarHeight);
    lv_obj_set_style_bg_color(bottomBar_, theme::Theme::surface(), 0);
    lv_obj_set_style_bg_opa(bottomBar_, LV_OPA_COVER, 0);
    lv_obj_set_style_pad_hor(bottomBar_, 12, 0);
    lv_obj_set_layout(bottomBar_, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(bottomBar_, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(bottomBar_, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    statusLabel_ = lv_label_create(bottomBar_);
    quickInfoLabel_ = lv_label_create(bottomBar_);
    clockLabel_ = lv_label_create(bottomBar_);

    lv_obj_set_style_text_color(statusLabel_, theme::Theme::textSecondary(), 0);
    lv_obj_set_style_text_color(quickInfoLabel_, theme::Theme::textSecondary(), 0);
    lv_obj_set_style_text_color(clockLabel_, theme::Theme::textPrimary(), 0);
}

void MainShell::rebuildSubmenu() {
    const auto mainCount = lv_obj_get_child_count(mainMenuPanel_);
    for (uint32_t i = 0; i < mainCount; ++i) {
        auto* button = lv_obj_get_child(mainMenuPanel_, i);
        const auto raw = reinterpret_cast<std::uintptr_t>(lv_obj_get_user_data(button));
        const auto section = static_cast<navigation::Section>(raw);
        setButtonStyle(button, section == navigator_.currentSection());
    }

    lv_obj_clean(submenuPanel_);

    auto* header = lv_label_create(submenuPanel_);
    lv_label_set_text(header, "Submenu");
    lv_obj_set_style_text_color(header, theme::Theme::textSecondary(), 0);

    const auto& entries = navigator_.submenuEntries();
    for (const auto& entry : entries) {
        auto* button = lv_button_create(submenuPanel_);
        lv_obj_set_size(button, lv_pct(100), config::Layout::touchButtonHeight);
        lv_obj_set_style_radius(button, 8, 0);
        lv_obj_add_event_cb(button, onSubmenuClicked, LV_EVENT_CLICKED, this);
        lv_obj_set_user_data(button, reinterpret_cast<void*>(static_cast<std::uintptr_t>(entry.route)));

        auto* label = lv_label_create(button);
        lv_label_set_text(label, entry.label);
        lv_obj_center(label);
        setButtonStyle(button, entry.route == navigator_.currentRoute());
    }
}

void MainShell::updateTopSectionTitle() {
    std::string label = "Seccion: ";
    label += navigation::sectionLabel(navigator_.currentSection());
    lv_label_set_text(currentSectionLabel_, label.c_str());
}

void MainShell::updateBottomStatus() {
    const auto mode = statusModel_.systemMode();
    const auto quick = statusModel_.quickInfo();
    const auto clock = statusModel_.clockText();

    lv_label_set_text(statusLabel_, mode.c_str());
    lv_label_set_text(quickInfoLabel_, quick.c_str());
    lv_label_set_text(clockLabel_, clock.c_str());
}

void MainShell::setButtonStyle(lv_obj_t* button, bool active) {
    lv_obj_set_style_bg_opa(button, LV_OPA_COVER, 0);
    lv_obj_set_style_border_width(button, active ? 1 : 0, 0);
    lv_obj_set_style_border_color(button, theme::Theme::accent(), 0);
    lv_obj_set_style_bg_color(button, active ? theme::Theme::accent() : theme::Theme::surfaceAlt(), 0);

    auto* label = lv_obj_get_child(button, 0);
    lv_obj_set_style_text_color(label, active ? lv_color_white() : theme::Theme::textPrimary(), 0);
}

} // namespace app::ui
