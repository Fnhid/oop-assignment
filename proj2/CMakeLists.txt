cmake_minimum_required(VERSION 3.10)
project(Proj2)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES
        main.cpp
        inf_int.cpp
)

set(HEADERS
        inf_int.h
)

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})
