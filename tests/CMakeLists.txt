add_executable(smoke_test smoke_test.cpp)

target_include_directories(smoke_test
    PRIVATE
        ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(smoke_test
    PRIVATE
        format_converter_lib
)

add_test(NAME smoke_test COMMAND smoke_test)
