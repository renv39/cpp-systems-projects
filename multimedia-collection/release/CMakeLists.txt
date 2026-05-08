cmake_minimum_required(VERSION 3.28)
project(release)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(release
        book.cpp
        book.h
        collection.cpp
        collection.h
        mediaItem.h
        movie.cpp
        movie.h
        settings.cpp
        settings.h
        spellchecker.cpp
        spellchecker.h
        tvShow.cpp
        tvShow.h
        tester_1_prof.cpp)
