/*
** EPITECH PROJECT, 2025
** pizza
** File description:
** SafeQueue
*/

#ifndef PIZZAQUEUE_HPP_
    #define PIZZAQUEUE_HPP_

#include "../common/plazza.hpp"
#include <cstddef>
#include <functional>
#include <queue>
#include <mutex>
#include <condition_variable> 
#include <thread>


class PizzaQueue {
    public:
        PizzaQueue(size_t maxSize) : _maxSize(maxSize) {}
        ~PizzaQueue() = default;

        bool push(PizzaType pizza) {
            std::unique_lock<std::mutex> lock(_mutex);
            if (_queue.size() >= _maxSize)
                return false;
            _queue.push(pizza);
            _cv.notify_one();
            return true;
        }

        std::function<void()> pop() {
            std::unique_lock<std::mutex> lock(_mutex);
            _cv.wait(lock, [this] { return !_queue.empty(); });
            PizzaType value = _queue.front();
            _queue.pop();
            return []() -> void { std::this_thread::sleep_for(std::chrono::milliseconds(1000)); };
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
        std::queue<PizzaType> _queue;
        std::mutex _mutex;
        std::condition_variable _cv;
};
#endif /* !PIZZAQUEUE_HPP_ */
