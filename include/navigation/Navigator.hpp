#pragma once

#include "navigation/Route.hpp"

#include <functional>
#include <vector>

namespace app::navigation {

struct NavEntry {
    Route route;
    const char* label;
};

class Navigator {
public:
    using RouteChangedCallback = std::function<void(Route)>;
    using SectionChangedCallback = std::function<void(Section)>;

    Navigator();

    void setRouteChangedCallback(RouteChangedCallback cb);
    void setSectionChangedCallback(SectionChangedCallback cb);

    void selectSection(Section section);
    void navigateTo(Route route);

    Section currentSection() const noexcept;
    Route currentRoute() const noexcept;
    const std::vector<NavEntry>& submenuEntries() const noexcept;

    static Section sectionFromRoute(Route route);
    static const std::vector<NavEntry>& entriesForSection(Section section);

private:
    void emitSectionChangedIfNeeded(Section newSection);
    void emitRouteChanged();

    Section currentSection_ {};
    Route currentRoute_ {};
    std::vector<NavEntry> currentEntries_;
    RouteChangedCallback routeChangedCb_;
    SectionChangedCallback sectionChangedCb_;
};

} // namespace app::navigation
