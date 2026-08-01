cmake_minimum_required(VERSION 3.20)
project(ClassRoster CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(roster_app
    main.cpp
    roster.cpp
    student.cpp
)

add_executable(roster_tests
    test_roster.cpp
    roster.cpp
    student.cpp
)