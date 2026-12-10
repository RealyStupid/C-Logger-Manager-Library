cmake_minimum_required(VERSION 3.10.0)
project(loggerman VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_library(loggerman STATIC
    src/loggerman.c
)

target_include_directories(loggerman
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# this is to create a quick demo for the logger manager
add_executable(loggerman_demo 
    examples/loggerman_demo.c
)

target_link_libraries(loggerman_demo
    PRIVATE
        loggerman
)

target_compile_options(loggerman PRIVATE -Wall -Wextra -Wpedantic -g -fsanitize=address)
target_link_options(loggerman PRIVATE -fsanitize=address)

target_compile_options(loggerman_demo PRIVATE -Wall -Wextra -Wpedantic -g -fsanitize=address)
target_link_options(loggerman_demo PRIVATE -fsanitize=address)