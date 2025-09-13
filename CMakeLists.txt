cmake_minimum_required(VERSION 3.29)
project(for_Kotlin)

set(CMAKE_CXX_STANDARD 23)

add_executable(for_Kotlin main.cpp
        Book.hpp
        Book.cpp
        User.hpp
        User.cpp
        Student.hpp
        Student.cpp
        Faculty.hpp
        Faculty.cpp
        Guest.hpp
        Guest.cpp
        Records.hpp
        Records.cpp
        Library.hpp
        Library.cpp)
