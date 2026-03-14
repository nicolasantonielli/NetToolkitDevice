#pragma once

#include "navigation/Navigator.hpp"
#include "system/StatusModel.hpp"

#include "lvgl.h"

#include <memory>

namespace app::views {
class BaseView;
}

namespace app::ui {

class MainShell {
public:
    explicit MainShell(navigation::Navigator& navigator);

    void build(lv_obj_t* root);
    void renderRoute(navigation::Route route);

private:
    static void onMainSectionClicked(lv_event_t* event);
    static void onSubmenuClicked(lv_event_t* event);

    void buildTopBar(lv_obj_t* parent);
    void buildMainContent(lv_obj_t* parent);
    void buildBottomBar(lv_obj_t* parent);
    void rebuildSubmenu();
    void updateTopSectionTitle();
    void updateBottomStatus();
    void setButtonStyle(lv_obj_t* button, bool active);

    navigation::Navigator& navigator_;
    system::StatusModel statusModel_;

    lv_obj_t* root_ {nullptr};
    lv_obj_t* topBar_ {nullptr};
    lv_obj_t* bottomBar_ {nullptr};
    lv_obj_t* mainMenuPanel_ {nullptr};
    lv_obj_t* submenuPanel_ {nullptr};
    lv_obj_t* viewContainer_ {nullptr};
    lv_obj_t* currentSectionLabel_ {nullptr};
    lv_obj_t* statusLabel_ {nullptr};
    lv_obj_t* clockLabel_ {nullptr};
    lv_obj_t* quickInfoLabel_ {nullptr};

    std::unique_ptr<views::BaseView> activeView_;
};

} // namespace app::ui
