cmake_minimum_required(VERSION 3.31)
project(coroutine_example LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(-Wall -Wextra -Wpedantic)

include_directories(include)

add_library(coroutine_lib STATIC
    src/coroutine_example.cpp
)

add_executable(coroutine_demo
    src/main.cpp
)

target_link_libraries(coroutine_demo PRIVATE coroutine_lib)