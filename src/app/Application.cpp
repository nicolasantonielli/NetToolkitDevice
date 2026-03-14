#include "app/Application.hpp"

#include "logging/Logger.hpp"

#include "lvgl.h"

#include <chrono>
#include <thread>

namespace app {

Application::Application()
    : shell_(navigator_) {}

void Application::initialize() {
    lv_init();
    app::logging::Logger::warn("LVGL initialized without display/input backend. Connect fbdev/DRM + evdev before production use.");

    auto* screen = lv_screen_active();
    shell_.build(screen);

    navigator_.navigateTo(navigation::Route::Home);
}

void Application::run() {
    using namespace std::chrono_literals;
    while (true) {
        lv_timer_handler();
        std::this_thread::sleep_for(10ms);
    }
}

} // namespace app
