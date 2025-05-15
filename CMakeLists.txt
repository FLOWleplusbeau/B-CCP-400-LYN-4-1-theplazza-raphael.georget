cmake_minimum_required(VERSION 3.31)
project(plazza)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

set(SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
set(INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include)

include_directories(${INCLUDE_DIR})

add_executable(plazza ${SRC_DIR}/main.cpp
        ${SRC_DIR}/Reception/Shell/Shell.cpp
        ${SRC_DIR}/Reception/AReception.cpp
)
