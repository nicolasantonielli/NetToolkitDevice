#pragma once

#include <string_view>

namespace app::navigation {

enum class Section {
    Home,
    IoT,
    Network,
    System,
    Settings,
    About
};

enum class Route {
    Home,
    IotOverview,
    IotSnifferPlaceholder,
    IotProtocolAnalyzer,
    IotSavedCaptures,
    IotSettings,
    NetworkHome,
    SystemHome,
    SettingsHome,
    AboutHome
};

inline constexpr std::string_view sectionLabel(Section section) {
    switch (section) {
    case Section::Home:
        return "Inicio";
    case Section::IoT:
        return "IoT";
    case Section::Network:
        return "Red";
    case Section::System:
        return "Sistema";
    case Section::Settings:
        return "Configuracion";
    case Section::About:
        return "Acerca de";
    }
    return "Inicio";
}

} // namespace app::navigation
