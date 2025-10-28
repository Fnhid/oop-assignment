cmake_minimum_required(VERSION 3.10)
project(Proj2)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES
        inf_int.cpp
        main.cpp
)

set(HEADERS
        inf_int.h
)

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})
