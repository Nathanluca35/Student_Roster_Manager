cmake_minimum_required(VERSION 4.3)
project(Student_Roster_Manager)

set(CMAKE_CXX_STANDARD 20)

add_executable(Student_Roster_Manager main.cpp
        Student.cpp
        Student.h)
