#pragma once

#include "navigation/Route.hpp"

#include <memory>

namespace app::views {

class BaseView;

class ViewFactory {
public:
    static std::unique_ptr<BaseView> create(navigation::Route route);
};

} // namespace app::views
