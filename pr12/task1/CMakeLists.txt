cmake_minimum_required(VERSION 3.10)
project(pr12 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

add_executable(pr12 main.cpp)
target_link_libraries(pr12 PRIVATE Threads::Threads)
