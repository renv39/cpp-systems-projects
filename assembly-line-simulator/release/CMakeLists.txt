cmake_minimum_required(VERSION 3.28)
project(release)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

set(COMMON_SOURCES
        CustomerOrder.cpp
        LineManager.cpp
        Station.cpp
        Utilities.cpp
        Workstation.cpp
)

add_executable(tester_1
        tester_1.cpp
        ${COMMON_SOURCES}
)

add_executable(tester_2
        tester_2.cpp
        ${COMMON_SOURCES}
)

add_executable(release
        CustomerOrder.cpp
        CustomerOrder.h
        LineManager.cpp
        LineManager.h
        Station.cpp
        Station.h
        tester_3.cpp
        Utilities.cpp
        Utilities.h
        Workstation.cpp
        Workstation.h)
