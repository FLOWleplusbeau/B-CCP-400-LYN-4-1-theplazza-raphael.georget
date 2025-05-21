/*
** EPITECH PROJECT, 2025
** pizza
** File description:
** SafeQueue
*/

#ifndef SAFEQUEUE_HPP_
    #define SAFEQUEUE_HPP_

    #include <queue>
    #include <mutex>
    #include <condition_variable>


template<typename T>
class SafeQueue {
    public:
        void push(T value) {
            std::unique_lock<std::mutex> lock(_mutex);
            _queue.push(value);
            _cv.notify_one();
        }

        bool tryPop(T& value) {
            std::unique_lock<std::mutex> lock(_mutex);
            if (_queue.empty())
                return false;
            value = _queue.front();
            _queue.pop();
            return true;
        }
        
        T pop() {
            std::unique_lock<std::mutex> lock(_mutex);
            _cv.wait(lock, [this] { return !_queue.empty(); });
            T value = _queue.front();
            _queue.pop();
            return value;
        }
    private:
        std::queue<T> _queue;
        std::mutex _mutex;
        std::condition_variable _cv;
};
        
#endif /* !SAFEQUEUE_HPP_ */
