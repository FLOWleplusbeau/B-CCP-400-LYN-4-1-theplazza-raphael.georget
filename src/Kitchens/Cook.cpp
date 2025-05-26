/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** Cook
*/

#include "Cook.hpp"

Cook::Cook(size_t id) : _id(id), _isBusy(false), _isRunning(true) {}

void Cook::start(std::function<std::function<void()>()> getTask) {
    _thread = std::thread([this, getTask]() {
        while (_isRunning) {
            auto task = getTask();
            if (task) {
                _isBusy = true;
                task();
                _isBusy = false;
            } else {
                _isRunning = false;
            }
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
