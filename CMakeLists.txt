cmake_minimum_required(VERSION 3.20)

project(order_book_simulator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(order_book_simulator
    src/main.cpp
)

target_include_directories(order_book_simulator PRIVATE include)

