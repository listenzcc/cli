cmake_minimum_required(VERSION 3.16)

project(inspect_cli LANGUAGES C)

add_executable(inspect
    demo/inspect.c
    src/inspect/inspect.c
)

target_include_directories(inspect PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src/inspect
)

target_compile_features(inspect PRIVATE c_std_11)

if(MSVC)
    target_compile_options(inspect PRIVATE /W4)
else()
    target_compile_options(inspect PRIVATE -Wall -Wextra -Wpedantic)
endif()
