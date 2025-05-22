/*
** EPITECH PROJECT, 2025
** pizza
** File description:
** SafeQueue
*/

#ifndef PIZZAQUEUE_HPP_
    #define PIZZAQUEUE_HPP_

#include "../common/Pizza.hpp"
#include <chrono>
#include <cstddef>
#include <functional>
#include <iostream>
#include <queue>
#include <mutex>
#include <condition_variable> 
#include <thread>


class PizzaQueue {
    public:
        PizzaQueue(size_t maxSize) : _maxSize(maxSize), _shutdown(false) {}
        ~PizzaQueue() = default;

        bool push(Pizza pizza) {
            std::unique_lock<std::mutex> lock(_mutex);
            if (_queue.size() >= _maxSize || _shutdown)
                return false;
            _queue.push(pizza);
            _cv.notify_one();
            return true;
        }

        std::function<void()> pop() {
            std::unique_lock<std::mutex> lock(_mutex);
            _cv.wait(lock, [this] { return !_queue.empty() || _shutdown; });
            if (_shutdown || _queue.empty())
                return nullptr;

            Pizza pizza = _queue.front();
            _queue.pop();
            return [pizza]() -> void {
                std::cout  << "Cooking pizza: " << pizza.type << std::endl;
                std::this_thread::sleep_for(std::chrono::seconds(pizza.getBaseBakingTime()));
                std::cout << "Pizza " << pizza.type << " is ready!" << std::endl;
            };
        }

        void shutdown() {
            std::unique_lock<std::mutex> lock(_mutex);
            _shutdown = true;
            _cv.notify_all();
        }

        size_t getSize() {
            std::unique_lock<std::mutex> lock(_mutex);
            return _queue.size();
        }

        bool atMaxSize() {
            std::unique_lock<std::mutex> lock(_mutex);
            return _queue.size() >= _maxSize;
        }
    private:
        size_t _maxSize;
        std::queue<Pizza> _queue;
        std::mutex _mutex;
        std::condition_variable _cv;
        bool _shutdown;
};
#endif /* !PIZZAQUEUE_HPP_ */
