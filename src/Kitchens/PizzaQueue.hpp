/*
** EPITECH PROJECT, 2025
** pizza
** File description:
** SafeQueue
*/

#ifndef PIZZAQUEUE_HPP_
    #define PIZZAQUEUE_HPP_

#include "../common/Pizza.hpp"
#include <cstddef>
#include <functional>
#include <queue>
#include <mutex>
#include <condition_variable> 


class PizzaQueue {
    public:
        PizzaQueue(size_t maxSize, int cookMul);
        ~PizzaQueue() = default;

        bool push(Pizza pizza);
        std::function<void()> pop();
        void shutdown();
        size_t getSize();
        bool atMaxSize();

    private:
        int _cookMul;
        size_t _maxSize;
        std::queue<Pizza> _queue;
        std::mutex _mutex;
        std::condition_variable _cv;
        bool _shutdown;
};
#endif /* !PIZZAQUEUE_HPP_ */
