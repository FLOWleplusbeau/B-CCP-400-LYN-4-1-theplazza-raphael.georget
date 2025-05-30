/*
** EPITECH PROJECT, 2025
** pizza
** File description:
** CookPool
*/

#include "CookPool.hpp"
#include "IngredientStock.hpp"

CookPool::CookPool(size_t nbCooks, int cookMul, MessageBuffer &messageBuffer, IngredientStock &stock)
    : _pizzaQueue(nbCooks * 2) {
    for (size_t i = 0; i < nbCooks; ++i) {
        auto cook = std::make_unique<Cook>(i, cookMul, messageBuffer, stock);
        cook->start([this]() {
            return _pizzaQueue.pop();
        });
        _cooks.push_back(std::move(cook));
    }
}

CookPool::~CookPool() {
    _pizzaQueue.shutdown();
    for (auto& cook : _cooks) {
        cook->stop();
    }
}

bool CookPool::submit(Pizza pizza) {
    return _pizzaQueue.push(pizza);
}

std::vector<bool> CookPool::getBusyStatus() const {
    std::vector<bool> status;
    status.reserve(_cooks.size());
    for (const auto& cook : _cooks) {
        status.push_back(cook->isBusy());
    }
    return status;
}

size_t CookPool::getBusyCount() const {
    size_t count = 0;
    for (const auto& cook : _cooks) {
        if (cook->isBusy()) count++;
    }
    return count;
}

size_t CookPool::getQueueSize() {
    return _pizzaQueue.getSize();
}
