#include "navigation/Navigator.hpp"

namespace app::navigation {

namespace {

const std::vector<NavEntry> kHomeEntries {
    {Route::Home, "Panel principal"}
};
const std::vector<NavEntry> kIotEntries {
    {Route::IotOverview, "Resumen IoT"},
    {Route::IotSnifferPlaceholder, "Sniffer IoT"},
    {Route::IotProtocolAnalyzer, "Analizador de protocolos"},
    {Route::IotSavedCaptures, "Capturas guardadas"},
    {Route::IotSettings, "Configuracion IoT"},
};
const std::vector<NavEntry> kNetworkEntries {
    {Route::NetworkHome, "Resumen de red"}
};
const std::vector<NavEntry> kSystemEntries {
    {Route::SystemHome, "Estado del sistema"}
};
const std::vector<NavEntry> kSettingsEntries {
    {Route::SettingsHome, "Preferencias"}
};
const std::vector<NavEntry> kAboutEntries {
    {Route::AboutHome, "Sobre la aplicacion"}
};

Route defaultRouteFor(Section section) {
    switch (section) {
    case Section::Home:
        return Route::Home;
    case Section::IoT:
        return Route::IotOverview;
    case Section::Network:
        return Route::NetworkHome;
    case Section::System:
        return Route::SystemHome;
    case Section::Settings:
        return Route::SettingsHome;
    case Section::About:
        return Route::AboutHome;
    }
    return Route::Home;
}

} // namespace

Navigator::Navigator()
    : currentSection_(Section::Home)
    , currentRoute_(Route::Home)
    , currentEntries_(entriesForSection(currentSection_)) {}

void Navigator::setRouteChangedCallback(RouteChangedCallback cb) {
    routeChangedCb_ = std::move(cb);
}

void Navigator::setSectionChangedCallback(SectionChangedCallback cb) {
    sectionChangedCb_ = std::move(cb);
}

void Navigator::selectSection(Section section) {
    currentEntries_ = entriesForSection(section);
    emitSectionChangedIfNeeded(section);
    navigateTo(defaultRouteFor(section));
}

void Navigator::navigateTo(Route route) {
    const auto section = sectionFromRoute(route);
    currentEntries_ = entriesForSection(section);
    emitSectionChangedIfNeeded(section);
    currentRoute_ = route;
    emitRouteChanged();
}

Section Navigator::currentSection() const noexcept {
    return currentSection_;
}

Route Navigator::currentRoute() const noexcept {
    return currentRoute_;
}

const std::vector<NavEntry>& Navigator::submenuEntries() const noexcept {
    return currentEntries_;
}

Section Navigator::sectionFromRoute(Route route) {
    switch (route) {
    case Route::Home:
        return Section::Home;
    case Route::IotOverview:
    case Route::IotSnifferPlaceholder:
    case Route::IotProtocolAnalyzer:
    case Route::IotSavedCaptures:
    case Route::IotSettings:
        return Section::IoT;
    case Route::NetworkHome:
        return Section::Network;
    case Route::SystemHome:
        return Section::System;
    case Route::SettingsHome:
        return Section::Settings;
    case Route::AboutHome:
        return Section::About;
    }
    return Section::Home;
}

const std::vector<NavEntry>& Navigator::entriesForSection(Section section) {
    switch (section) {
    case Section::Home:
        return kHomeEntries;
    case Section::IoT:
        return kIotEntries;
    case Section::Network:
        return kNetworkEntries;
    case Section::System:
        return kSystemEntries;
    case Section::Settings:
        return kSettingsEntries;
    case Section::About:
        return kAboutEntries;
    }
    return kHomeEntries;
}

void Navigator::emitSectionChangedIfNeeded(Section newSection) {
    if (currentSection_ == newSection) {
        return;
    }
    currentSection_ = newSection;
    if (sectionChangedCb_) {
        sectionChangedCb_(newSection);
    }
}

void Navigator::emitRouteChanged() {
    if (routeChangedCb_) {
        routeChangedCb_(currentRoute_);
    }
}

} // namespace app::navigation
