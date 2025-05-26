/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** Cook
*/

#include "Cook.hpp"
#include <functional>
#include <optional>

Cook::Cook(size_t id, int cookMul, MessageBuffer &messageBuffer)
    : _id(id), _cookMul(cookMul), _messageBuffer(messageBuffer),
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
            _isBusy = true;
            int bakingTimeSeconds = pizza.getBaseBakingTime() * _cookMul;
            std::string message = "Cook " + std::to_string(_id)
                + " is preparing " + pizza.toString()
                + " for " + std::to_string(bakingTimeSeconds) + " seconds.";
            _messageBuffer.write(message);
            std::this_thread::sleep_for(std::chrono::seconds(bakingTimeSeconds));
            message = "Cook " + std::to_string(_id)
                + " finished preparing " + pizza.toString() + ".";
            _messageBuffer.write(message);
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
