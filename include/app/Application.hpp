#pragma once

#include "navigation/Navigator.hpp"
#include "ui/MainShell.hpp"

namespace app {

class Application {
public:
    Application();

    void initialize();
    void run();

private:
    navigation::Navigator navigator_;
    ui::MainShell shell_;
};

} // namespace app
