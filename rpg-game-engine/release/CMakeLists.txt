cmake_minimum_required(VERSION 3.28)
project(release)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(release
        abilities.h
        character.h
        health.h
        tester_1.cpp
        weapons.h
        CharacterTpl.h
        barbarian.h
        archer.h
        rogue.h
        team.cpp
        team.h
        guild.cpp
        guild.h)
