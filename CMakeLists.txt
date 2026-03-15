cmake_minimum_required(VERSION 3.28)
project(lab2)

set(CMAKE_CXX_STANDARD 20)
add_subdirectory(tree)
include_directories(ST)
add_executable(lab2 main.cpp)
target_link_libraries(lab2 ST)

