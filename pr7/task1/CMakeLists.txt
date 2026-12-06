cmake_minimum_required(VERSION 3.10)
project(pr7 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(TIME_METER_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../pr2/task1")
if(WIN32)
    set(TIMER_SOURCE "${TIME_METER_DIR}/timer_win.cpp")
else()
    set(TIMER_SOURCE "${TIME_METER_DIR}/timer_lin.cpp")
endif()

add_executable(pr7 main.cpp "${TIME_METER_DIR}/time_meter.cpp" "${TIMER_SOURCE}")
target_include_directories(pr7 PRIVATE "${TIME_METER_DIR}")
