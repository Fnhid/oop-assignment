cmake_minimum_required(VERSION 3.10)
project(Prob2)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES
        a.cpp
        Student.cpp
        StudentManager.cpp
        FileHandler.cpp
        InsertionValidator.cpp
)

set(HEADERS
        a.h
        Student.h
        StudentManager.h
        FileHandler.h
        InsertionValidator.h
)

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})
