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
