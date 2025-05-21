cmake_minimum_required(VERSION 3.31)
project(plazza)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

set(SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
set(INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include)

include_directories(${INCLUDE_DIR})

# ============================
# Exec sans Bonus
# ============================
add_executable(plazza ${SRC_DIR}/main.cpp
        ${SRC_DIR}/Reception/Shell/Shell.cpp
        ${SRC_DIR}/Reception/AReception.cpp
)

# ============================
# Exec avec Bonus
# ============================
find_package(SFML 2 REQUIRED COMPONENTS graphics window system)
add_executable(plazza_gui
        ${SRC_DIR}/main_gui.cpp
        ${SRC_DIR}/Reception/Shell/Shell.cpp
        ${SRC_DIR}/Reception/AReception.cpp
)

target_link_libraries(plazza_gui
        sfml-graphics
        sfml-window
        sfml-system
)
