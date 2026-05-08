set(APP_SOURCES
    app/Application.cpp
    core/ConverterService.cpp
    gui/MainWindow.cpp
)

add_library(format_converter_lib STATIC ${APP_SOURCES})

target_include_directories(format_converter_lib
    PUBLIC
        ${CMAKE_SOURCE_DIR}/include
)

add_executable(format_converter main.cpp)

target_link_libraries(format_converter
    PRIVATE
        format_converter_lib
)

target_include_directories(format_converter PRIVATE ${CMAKE_SOURCE_DIR}/include)
