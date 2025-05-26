/*
** EPITECH PROJECT, 2025
** pizza
** File description:
** PizzaQueue implementation
*/

#include "PizzaQueue.hpp"
#include <thread>
#include <iostream>
#include <chrono>


PizzaQueue::PizzaQueue(size_t maxSize, int cookMul) : _maxSize(maxSize), _cookMul(cookMul), _shutdown(false) {}

bool PizzaQueue::push(Pizza pizza) {
    std::unique_lock<std::mutex> lock(_mutex);
    if (_queue.size() >= _maxSize || _shutdown)
        return false;
    _queue.push(pizza);
    _cv.notify_one();
    return true;
}

std::function<void()> PizzaQueue::pop() {
    std::unique_lock<std::mutex> lock(_mutex);
    
    // Wait until there's a pizza in the queue or shutdown is requested
    _cv.wait(lock, [this] { return !_queue.empty() || _shutdown; });
    
    // Return nullptr if shutting down or queue is empty
    if (_shutdown || _queue.empty())
        return nullptr;

    // Get the next pizza to cook
    Pizza pizza = _queue.front();
    _queue.pop();
    
    int cookingMultiplier = _cookMul;
    
    // Return a lambda function that will cook the pizza
    return [pizza, cookingMultiplier]() -> void {
        std::cout << "Cooking pizza: " << pizza.toString() << std::endl;
        int bakingTimeSeconds = pizza.getBaseBakingTime() * cookingMultiplier;
        std::cout << "Baking time: " << bakingTimeSeconds << " seconds." << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(bakingTimeSeconds));
        std::cout << "Pizza " << pizza.toString() << " is ready!" << std::endl;
    };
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
