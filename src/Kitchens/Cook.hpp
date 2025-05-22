/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** ThreadWorke
*/

#ifndef WORKER_THREAD_HPP_
    #define WORKER_THREAD_HPP_

#include <thread>
#include <atomic>
#include <functional>

// Cook aka WorkerThread
class Cook {
    public:
        Cook(size_t id) : _id(id), _isBusy(false), _isRunning(true) {}

        void start(std::function<std::function<void()>()> getTask) {
            _thread = std::thread([this, getTask]() {
                while (_isRunning) {
                    auto task = getTask();
                    if (task) {
                        _isBusy = true;
                        task();
                        _isBusy = false;
                    } else {
                        _isRunning = false;
                    }
                }
            });
        }

        void stop() {
            _isRunning = false;
            if (_thread.joinable()) {
                _thread.join();
            }
        }

        bool isBusy() const {
            return _isBusy;
        }

        size_t getId() const {
            return _id;
        }

    private:
        size_t _id;
        std::thread _thread;
        std::atomic<bool> _isBusy;
        std::atomic<bool> _isRunning;
};

#endif /* !WORKER_THREAD_HPP_ */