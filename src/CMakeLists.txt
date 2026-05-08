find_package(Qt5 COMPONENTS Core Gui Widgets REQUIRED)

set(APP_SOURCES
    app/Application.cpp
    core/ConverterService.cpp
    gui/MainWindow.cpp
)

set(APP_HEADERS
    ${CMAKE_SOURCE_DIR}/include/gui/MainWindow.h
)

add_library(format_converter_lib STATIC ${APP_SOURCES})
target_sources(format_converter_lib PRIVATE ${APP_HEADERS})

set_target_properties(format_converter_lib PROPERTIES
    AUTOMOC ON
)

target_include_directories(format_converter_lib
    PUBLIC
        ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(format_converter_lib
    PUBLIC
        Qt5::Core Qt5::Gui Qt5::Widgets
)

# FetchContent for header-only dependencies
include(FetchContent)

FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.2
)
FetchContent_MakeAvailable(nlohmann_json)

FetchContent_Declare(
    tomlplusplus
    GIT_REPOSITORY https://github.com/marzer/tomlplusplus.git
    # Use the repository head to avoid missing/tag mismatches on this system.
    # For reproducible builds you can pin a specific tag later.
    GIT_TAG master
)
FetchContent_MakeAvailable(tomlplusplus)

FetchContent_Declare(
    yaml_cpp
    GIT_REPOSITORY https://github.com/jbeder/yaml-cpp.git
    GIT_TAG master
)
FetchContent_MakeAvailable(yaml_cpp)

# yaml-cpp is provided as a FetchContent subproject above; skip find_package
# which may fail on systems without a yaml-cpp CMake config installed.

# Determine yaml-cpp target provided by subproject or config
if (TARGET yaml-cpp)
    set(YAML_CPP_TARGET yaml-cpp)
elseif (TARGET YAML::yaml-cpp)
    set(YAML_CPP_TARGET YAML::yaml-cpp)
else()
    message(FATAL_ERROR "yaml-cpp target not found; check FetchContent or install yaml-cpp development package")
endif()

target_link_libraries(format_converter_lib
    PUBLIC
        nlohmann_json::nlohmann_json
        tomlplusplus::tomlplusplus
        ${YAML_CPP_TARGET}
)

add_executable(format_converter main.cpp)

set_target_properties(format_converter PROPERTIES
    AUTOMOC ON
)

target_link_libraries(format_converter
    PRIVATE
        format_converter_lib
        Qt5::Core Qt5::Gui Qt5::Widgets
)

target_include_directories(format_converter PRIVATE ${CMAKE_SOURCE_DIR}/include)
