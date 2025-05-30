/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** Cook
*/

#ifndef WORKER_THREAD_HPP_
    #define WORKER_THREAD_HPP_

#include <optional>
#include <thread>
#include <atomic>
#include <functional>
#include "../common/Pizza.hpp"
#include "../common/MessageBuffer.hpp"
#include "IngredientStock.hpp"


class Cook {
    public:
        Cook(size_t id, int cookMul, MessageBuffer &messageBuffer, IngredientStock &stock);
        ~Cook();

        void start(std::function<std::optional<Pizza>()> getPizza);
        void stop();
        bool isBusy() const;
        size_t getId() const;

    private:
        void cookPizza(const Pizza& pizza);
        void sendMessage(const std::string& message);

        size_t _id;
        int _cookMul;
        MessageBuffer &_messageBuffer;
        IngredientStock &_stock;
        std::thread _thread;
        std::atomic<bool> _isBusy;
        std::atomic<bool> _isRunning;
};

#endif /* !WORKER_THREAD_HPP_ */