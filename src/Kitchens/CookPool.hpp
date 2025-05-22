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
#include "PizzaQueue.hpp"
#include "Cook.hpp"

// CookPool aka ThreadPool
class CookPool {
    public:
        CookPool(size_t nbCooks): _pizzaQueue(nbCooks) {
            for (size_t i = 0; i < nbCooks; ++i) {
                auto cook = std::make_unique<Cook>(i);
                cook->start([this]() {
                    return _pizzaQueue.pop();
                });
                _cooks.push_back(std::move(cook));
            }
        }

        ~CookPool() {
            _pizzaQueue.shutdown();
            for (auto& cook : _cooks) {
                cook->stop();
            }
        }

        bool submit(PizzaType pizza) {
            return _pizzaQueue.push(pizza);
        }

        std::vector<bool> getBusyStatus() const {
            std::vector<bool> status;
            status.reserve(_cooks.size());
            for (const auto& cook : _cooks) {
                status.push_back(cook->isBusy());
            }
            return status;
        }

        size_t getBusyCount() const {
            size_t count = 0;
            for (const auto& cook : _cooks) {
                if (cook->isBusy()) count++;
            }
            return count;
        }

        size_t getQueueSize() {
            return _pizzaQueue.getSize();
        }

    private:
        PizzaQueue _pizzaQueue;
        std::vector<std::unique_ptr<Cook>> _cooks;
};


#endif /* !COOKPOOL_HPP_ */
