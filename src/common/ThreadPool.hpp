/*
** EPITECH PROJECT, 2025
** pizza
** File description:
** ThreadPool
*/

#ifndef THREADPOOL_HPP_
    #define THREADPOOL_HPP_

#include <vector>
#include <memory>
#include "SafeQueue.hpp"
#include "WorkerThread.hpp"

class ThreadPool {
    public:
        ThreadPool(size_t threadCount) {
            for (size_t i = 0; i < threadCount; ++i) {
                auto worker = std::make_unique<WorkerThread>(i);
                worker->start([this]() {
                    return _tasks.pop();
                });
                _workers.push_back(std::move(worker));
            }
        }

        ~ThreadPool() {
            for (auto& worker : _workers) {
                worker->stop();
            }
        }

        void submit(std::function<void()> task) {
            _tasks.push(std::move(task));
        }

        std::vector<bool> getBusyStatus() const {
            std::vector<bool> status;
            status.reserve(_workers.size());
            for (const auto& worker : _workers) {
                status.push_back(worker->isBusy());
            }
            return status;
        }

        size_t getBusyCount() const {
            size_t count = 0;
            for (const auto& worker : _workers) {
                if (worker->isBusy()) count++;
            }
            return count;
        }

    private:
        SafeQueue<std::function<void()>> _tasks;
        std::vector<std::unique_ptr<WorkerThread>> _workers;
};


#endif /* !THREADPOOL_HPP_ */
