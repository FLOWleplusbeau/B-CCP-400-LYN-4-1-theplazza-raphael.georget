/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** Cook
*/

#include "Cook.hpp"
#include <functional>
#include <iostream>
#include <optional>

Cook::Cook(size_t id, int cookMul)
    : _id(id), _cookMul(cookMul), _isBusy(false), _isRunning(true) {}

void Cook::start(std::function<std::optional<Pizza>()> getPizza) {
    _thread = std::thread([this, getPizza]() {
        while (_isRunning) {
            std::optional<Pizza> pizza_opt = getPizza();
            if (!pizza_opt.has_value()) {
                continue;
            }
            Pizza pizza = pizza_opt.value();
            _isBusy = true;
            std::cout << "Cooking pizza: " << pizza.toString() << std::endl;
            int bakingTimeSeconds = pizza.getBaseBakingTime() * _cookMul;
            std::cout << "Baking time: " << bakingTimeSeconds << " seconds." << std::endl;
            std::this_thread::sleep_for(std::chrono::seconds(bakingTimeSeconds));
            std::cout << "Pizza " << pizza.toString() << " is ready!" << std::endl;
            _isBusy = false;
        }
    });
}

void Cook::stop() {
    _isRunning = false;
    if (_thread.joinable()) {
        _thread.join();
    }
}

bool Cook::isBusy() const {
    return _isBusy;
}

size_t Cook::getId() const {
    return _id;
}
