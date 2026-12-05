cmake_minimum_required(VERSION 4.4)
project(CampusLockerDay2 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_executable(CampusLockerDay2
        main.cpp
        LockerTypes.h
        LockerCell.h
        LockerCell.cpp
        LockerService.h
        LockerService.cpp)
if(MSVC)
    target_compile_options(CampusLockerDay2 PRIVATE /W4 /utf-8)
else()
    target_compile_options(CampusLockerDay2 PRIVATE -Wall -Wextra -Wpedantic)
endif()