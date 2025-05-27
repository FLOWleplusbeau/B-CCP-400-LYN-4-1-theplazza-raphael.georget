/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** MessageBuffer
*/

#ifndef MESSAGEBUFFER_HPP_
#define MESSAGEBUFFER_HPP_

#include <cstdint>
#include <vector>
#include <mutex>

class MessageBuffer {
    public:
        void write(const std::vector<uint8_t> &message) {
            std::lock_guard<std::mutex> lock(_mutex);
            _buffer.push_back(message);
        }

        std::vector<std::vector<uint8_t>> read() {
            std::lock_guard<std::mutex> lock(_mutex);
            std::vector<std::vector<uint8_t>> message = _buffer;
            _buffer.clear();
            return message;
        }

        bool hasMessages() {
            std::lock_guard<std::mutex> lock(_mutex);
            return !_buffer.empty();
        }
    private:
        std::vector<std::vector<uint8_t>> _buffer;
        std::mutex _mutex;
};

#endif /* !MESSAGEBUFFER_HPP_ */
