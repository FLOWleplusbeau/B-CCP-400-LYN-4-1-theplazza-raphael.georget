/*
** EPITECH PROJECT, 2025
** pizza
** File description:
** PizzaQueue implementation
*/

#include "PizzaQueue.hpp"
#include <optional>

PizzaQueue::PizzaQueue(size_t maxSize) : _maxSize(maxSize), _shutdown(false) {}

bool PizzaQueue::push(Pizza pizza) {
    std::unique_lock<std::mutex> lock(_mutex);
    if (_queue.size() >= _maxSize || _shutdown)
        return false;
    _queue.push(pizza);
    _cv.notify_one();
    return true;
}

std::optional<Pizza> PizzaQueue::pop() {
    std::unique_lock<std::mutex> lock(_mutex);
    
    // Wait until there's a pizza in the queue or shutdown is requested
    _cv.wait(lock, [this] { return !_queue.empty() || _shutdown; });
    
    if (_shutdown || _queue.empty())
        return std::nullopt;

    // Get the next pizza to cook
    Pizza pizza = _queue.front();
    _queue.pop();
    return pizza;
}

void PizzaQueue::shutdown() {
    std::unique_lock<std::mutex> lock(_mutex);
    _shutdown = true;
    _cv.notify_all();
}

size_t PizzaQueue::getSize() {
    std::unique_lock<std::mutex> lock(_mutex);
    return _queue.size();
}

bool PizzaQueue::atMaxSize() {
    std::unique_lock<std::mutex> lock(_mutex);
    return _queue.size() >= _maxSize;
}
