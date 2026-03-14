cmake_minimum_required(VERSION 3.20)
project(portable_research_shell VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(APP_STRICT_WARNINGS "Enable strict compiler warnings" ON)
option(APP_FETCH_LVGL "Fetch LVGL automatically when not installed" ON)

find_package(lvgl CONFIG QUIET)

if(NOT TARGET lvgl::lvgl AND NOT TARGET lvgl)
    if(APP_FETCH_LVGL)
        include(FetchContent)
        set(LV_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
        set(LV_BUILD_DEMOS OFF CACHE BOOL "" FORCE)
        FetchContent_Declare(
            lvgl
            GIT_REPOSITORY https://github.com/lvgl/lvgl.git
            GIT_TAG v9.1.0
            GIT_SHALLOW TRUE
        )
        FetchContent_MakeAvailable(lvgl)
    else()
        message(FATAL_ERROR "LVGL not found. Install LVGL 9 or enable APP_FETCH_LVGL.")
    endif()
endif()

if(TARGET lvgl::lvgl)
    set(APP_LVGL_TARGET lvgl::lvgl)
elseif(TARGET lvgl)
    set(APP_LVGL_TARGET lvgl)
else()
    message(FATAL_ERROR "LVGL target not available after dependency resolution.")
endif()

set(APP_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(portable_research_shell
    src/main.cpp
    src/app/Application.cpp
    src/navigation/Navigator.cpp
    src/theme/Theme.cpp
    src/ui/MainShell.cpp
    src/views/PlaceholderView.cpp
    src/views/ViewFactory.cpp
    src/widgets/InfoCard.cpp
    src/system/StatusModel.cpp
)

target_include_directories(portable_research_shell
    PRIVATE
        ${APP_INCLUDE_DIR}
)

target_link_libraries(portable_research_shell
    PRIVATE
        ${APP_LVGL_TARGET}
)

if(APP_STRICT_WARNINGS)
    if(MSVC)
        target_compile_options(portable_research_shell PRIVATE /W4 /permissive-)
    else()
        target_compile_options(portable_research_shell PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endif()
