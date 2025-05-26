/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** Cook
*/

#ifndef WORKER_THREAD_HPP_
    #define WORKER_THREAD_HPP_

#include <thread>
#include <atomic>
#include <functional>

class Cook {
    public:
        Cook(size_t id);

        void start(std::function<std::function<void()>()> getTask);
        void stop();
        bool isBusy() const;
        size_t getId() const;

    private:
        size_t _id;
        std::thread _thread;
        std::atomic<bool> _isBusy;
        std::atomic<bool> _isRunning;
};

#endif /* !WORKER_THREAD_HPP_ */