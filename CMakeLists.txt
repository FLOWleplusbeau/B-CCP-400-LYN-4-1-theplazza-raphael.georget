cmake_minimum_required(VERSION 3.27)
project(plazza)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

set(SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
set(BONUS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/bonus)
set(INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include)
set(TEST_DIR ${CMAKE_CURRENT_SOURCE_DIR}/tests)

include_directories(${INCLUDE_DIR})

# ============================
# Exec sans Bonus
# ============================
add_executable(plazza ${SRC_DIR}/main.cpp
        ${SRC_DIR}/Reception/Shell/Shell.cpp
        ${SRC_DIR}/Reception/AReception.cpp
        ${SRC_DIR}/Reception/KitchenConnection.cpp
        ${SRC_DIR}/Kitchens/Kitchen.cpp
        ${SRC_DIR}/Kitchens/IngredientStock.cpp
        ${SRC_DIR}/Kitchens/CookPool.cpp
        ${SRC_DIR}/Kitchens/Cook.cpp
        ${SRC_DIR}/common/communication/ASocket.cpp
        ${SRC_DIR}/common/communication/UnixSocket.cpp
        ${SRC_DIR}/common/communication/UnixAddress.cpp
        ${SRC_DIR}/common/communication/Poller.cpp
        ${SRC_DIR}/common/communication/ConnectionHandler.cpp
        ${SRC_DIR}/common/Pizza.cpp
        ${SRC_DIR}/common/Logger.cpp
        ${SRC_DIR}/common/Ingredient.cpp
        ${SRC_DIR}/Kitchens/PizzaQueue.cpp
        ${SRC_DIR}/Reception/KitchenManager.cpp
        ${SRC_DIR}/Reception/KitchenConnectionHandler.cpp
)

# ============================
# Exec avec Bonus
# ============================
find_package(SFML 2 REQUIRED COMPONENTS graphics window system)
add_executable(plazza_gui
        ${BONUS_DIR}/main_gui.cpp
        ${SRC_DIR}/Reception/Shell/Shell.cpp
        ${SRC_DIR}/Reception/AReception.cpp
        ${SRC_DIR}/Reception/KitchenConnection.cpp
        ${SRC_DIR}/Reception/KitchenManager.cpp
        ${SRC_DIR}/Reception/KitchenConnectionHandler.cpp
        ${SRC_DIR}/Kitchens/Kitchen.cpp
        ${SRC_DIR}/Kitchens/IngredientStock.cpp
        ${SRC_DIR}/Kitchens/CookPool.cpp
        ${SRC_DIR}/Kitchens/Cook.cpp
        ${SRC_DIR}/Kitchens/PizzaQueue.cpp
        ${SRC_DIR}/common/communication/ASocket.cpp
        ${SRC_DIR}/common/communication/UnixSocket.cpp
        ${SRC_DIR}/common/communication/UnixAddress.cpp
        ${SRC_DIR}/common/communication/Poller.cpp
        ${SRC_DIR}/common/communication/ConnectionHandler.cpp
        ${SRC_DIR}/common/Pizza.cpp
        ${SRC_DIR}/common/Logger.cpp
        ${SRC_DIR}/common/Ingredient.cpp
        # Bonus :
        ${BONUS_DIR}/Window.cpp
)

target_link_libraries(plazza_gui
        sfml-graphics
        sfml-window
        sfml-system
)

# ============================
# Tests Configuration
# ============================
include(CTest)
enable_testing()

find_package(PkgConfig REQUIRED)
pkg_check_modules(CRITERION REQUIRED criterion)
include_directories(${CRITERION_INCLUDE_DIRS})

add_executable(unit_tests
        ${TEST_DIR}/Test_reception.cpp
        ${TEST_DIR}/Test_pizza.cpp
        ${SRC_DIR}/Reception/AReception.cpp
        ${SRC_DIR}/Reception/KitchenConnection.cpp
        ${SRC_DIR}/Kitchens/Kitchen.cpp
        ${SRC_DIR}/Kitchens/IngredientStock.cpp
        ${SRC_DIR}/Kitchens/CookPool.cpp
        ${SRC_DIR}/Kitchens/Cook.cpp
        ${SRC_DIR}/Kitchens/PizzaQueue.cpp
        ${SRC_DIR}/common/communication/ASocket.cpp
        ${SRC_DIR}/common/communication/UnixSocket.cpp
        ${SRC_DIR}/common/communication/UnixAddress.cpp
        ${SRC_DIR}/common/communication/Poller.cpp
        ${SRC_DIR}/common/communication/ConnectionHandler.cpp
        ${SRC_DIR}/common/Pizza.cpp
        ${SRC_DIR}/common/Logger.cpp
        ${SRC_DIR}/common/Ingredient.cpp
)

target_link_libraries(unit_tests ${CRITERION_LIBRARIES})
target_compile_options(unit_tests PRIVATE --coverage)
target_link_options(unit_tests PRIVATE --coverage)

add_test(NAME unit_tests COMMAND unit_tests)
