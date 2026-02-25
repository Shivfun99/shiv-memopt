cmake_minimum_required(VERSION 3.10)
project(shiv-memopt)

set(CMAKE_CXX_STANDARD 17)

include_directories(include)

add_executable(shiv-memopt
    src/main.cpp
    src/controller.cpp
    src/enforcer.cpp
    src/ksm.cpp
    src/launcher.cpp
    src/logger.cpp
    src/monitor.cpp
    src/utils.cpp
    src/zram.cpp
)

target_link_libraries(shiv-memopt pthread)