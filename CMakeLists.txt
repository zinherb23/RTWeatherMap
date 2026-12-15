cmake_minimum_required(VERSION 3.21)

project(RTWeatherMap VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# a default install
find_package(Qt6 6.4 REQUIRED COMPONENTS Core Widgets Network Test)

# turn on AUTOMOC (classes with Q_OBJECT) and AUTORCC (resources)
qt_standard_project_setup()

if(MSVC)
    # use to read Chinese text
    add_compile_options(/W4 /utf-8)
else()
    add_compile_options(-Wall -Wextra)
endif()

enable_testing()

# core: the non-UI code
qt_add_library(core STATIC
    src/core/Observation.h
    src/core/GeoProjection.h    src/core/GeoProjection.cpp
    src/core/CwaParser.h        src/core/CwaParser.cpp
    src/core/WeatherService.h   src/core/WeatherService.cpp
    src/core/StationModel.h     src/core/StationModel.cpp
)
target_link_libraries(core PUBLIC Qt6::Core Qt6::Network)
target_include_directories(core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_compile_definitions(core PRIVATE RT_CONFIG_FILE="${CMAKE_CURRENT_SOURCE_DIR}/config.ini")

# app
qt_add_executable(rt_weather_map WIN32 MACOSX_BUNDLE
    src/main.cpp
    src/ui/MainWindow.h      src/ui/MainWindow.cpp
    src/ui/MapView.h         src/ui/MapView.cpp
    src/ui/StationMarker.h   src/ui/StationMarker.cpp
)

# resource system: these files are compiled into the .exe
qt_add_resources(rt_weather_map "app_assets"
    PREFIX "/"
    FILES
        resources/images/taiwan.png
        resources/data/sample_observation.json
)

target_link_libraries(rt_weather_map PRIVATE core Qt6::Widgets)

add_subdirectory(tests)
