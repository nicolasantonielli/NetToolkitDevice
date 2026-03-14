#include "app/Application.hpp"
#include "logging/Logger.hpp"

int main() {
    app::Application application;
    application.initialize();
    application.run();
    app::logging::Logger::info("Application closed.");
    return 0;
}
