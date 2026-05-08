cmake_minimum_required(VERSION 3.28.3)
project(release)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(release
        tester_1.cpp
        settings.cpp
        settings.h
        event.cpp
        event.h
        logger.cpp
        logger.h
        timeMonitor.cpp
        timeMonitor.h
        dictionary.cpp
        dictionary.h
)
target_compile_options(release PRIVATE -Wall -g -Werror)
add_compile_options(
        -Wall
        -std=c++17
        -g
)