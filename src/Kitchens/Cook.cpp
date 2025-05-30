/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** Cook
*/

#include "Cook.hpp"
#include "IngredientStock.hpp"
#include <cstdint>
#include <functional>
#include <optional>
#include <vector>

Cook::Cook(size_t id, int cookMul, MessageBuffer &messageBuffer, IngredientStock &stock)
    : _id(id), _cookMul(cookMul), _messageBuffer(messageBuffer), _stock(stock),
    _isBusy(false), _isRunning(true) {}

Cook::~Cook() {}

void Cook::start(std::function<std::optional<Pizza>()> getPizza) {
    _thread = std::thread([this, getPizza]() {
        while (_isRunning) {
            std::optional<Pizza> pizza_opt = getPizza();
            if (!pizza_opt.has_value()) {
                continue;
            }
            Pizza pizza = pizza_opt.value();
            cookPizza(pizza);
        }
    });
}

void Cook::cookPizza(const Pizza& pizza) {
    _isBusy = true;
    int bakingTimeSeconds = pizza.getBaseBakingTime() * _cookMul;
    std::string message = "Cook " + std::to_string(_id)
        + " is preparing " + pizza.toString()
        + " for " + std::to_string(bakingTimeSeconds) + " seconds.";
    std::vector<uint8_t> data(message.begin(), message.end());
    _messageBuffer.write(data);
    std::this_thread::sleep_for(std::chrono::seconds(bakingTimeSeconds));
    message = "FINISHED Cook " + std::to_string(_id)
        + " finished preparing " + pizza.toString() + ".";
    std::vector<uint8_t> data2(message.begin(), message.end());
    _messageBuffer.write(data2);
    _isBusy = false;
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
