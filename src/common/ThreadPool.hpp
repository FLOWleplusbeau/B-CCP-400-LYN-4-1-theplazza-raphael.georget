/*
** EPITECH PROJECT, 2025
** pizza
** File description:
** ThreadPool
*/

#ifndef THREADPOOL_HPP_
    #define THREADPOOL_HPP_

#include <functional>
#include <vector>
#include <thread>
#include <atomic>
#include "SafeQueue.hpp"

class ThreadPool {
    public:
        ThreadPool(size_t threadCount) {
            for (size_t i = 0; i < threadCount; ++i) {
                _threads.emplace_back([this] {
                    while (_running) {
                        auto task = _tasks.pop();
                        if (task) task();
                    }
                });
            }
        }
    
        ~ThreadPool() {
            _running = false;
            for (size_t i = 0; i < _threads.size(); ++i)
                _tasks.push([]{});
            for (auto& t : _threads)
                t.join();
        }
    
        void submit(std::function<void()> task) {
            _tasks.push(std::move(task));
        }
        private:
            SafeQueue<std::function<void()>> _tasks;
            std::vector<std::thread> _threads;
            std::atomic<bool> _running{true};
    };


#endif /* !THREADPOOL_HPP_ */
