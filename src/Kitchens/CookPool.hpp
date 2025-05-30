/*
** EPITECH PROJECT, 2025
** pizza
** File description:
** CookPool
*/

#ifndef COOKPOOL_HPP_
    #define COOKPOOL_HPP_

#include <cstddef>
#include <vector>
#include <memory>
#include "../common/MessageBuffer.hpp"
#include "IngredientStock.hpp"
#include "PizzaQueue.hpp"
#include "Cook.hpp"

// CookPool aka ThreadPool
class CookPool {
    public:
        CookPool(size_t nbCooks, int cookMul, MessageBuffer &messageBuffer, IngredientStock &stock);
        ~CookPool();

        bool submit(Pizza pizza);
        std::vector<bool> getBusyStatus() const;
        size_t getBusyCount() const;
        size_t getQueueSize();

    private:
        PizzaQueue _pizzaQueue;
        std::vector<std::unique_ptr<Cook>> _cooks;
};

#endif /* !COOKPOOL_HPP_ */
