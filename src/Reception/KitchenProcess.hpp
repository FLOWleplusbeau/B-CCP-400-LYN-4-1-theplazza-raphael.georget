/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** KitchenProcess
*/

#ifndef KITCHENPROCESS_HPP_
    #define KITCHENPROCESS_HPP_

#include "../common/communication/UnixSocket.hpp"
#include "../common/Pizza.hpp"
#include <cstdint>
#include <sys/wait.h>
#include <vector>


class KitchenProcess {
    public:
        KitchenProcess(int pid, int socketFd)
        : _pid(pid), _socket(socketFd) {}
        ~KitchenProcess() {};

        int getAvailbility() {
            std::vector<uint8_t> message = {1};
            std::vector<uint8_t> buffer(1024);
            _socket.send(message);
            _socket.recv(buffer);
            return buffer[0];
        }
        void sendPizza(const Pizza &pizza) {
            std::string string = "ORDER " + std::to_string(static_cast<int>(pizza.getType())) + " " + std::to_string(static_cast<int>(pizza.getSize())) + "\n";
            std::vector<uint8_t> message(string.begin(), string.end());
            _socket.send(message);
        };
        int getPid() const {
            return _pid;
        };
        int getSocketFd() const {
            return _socket.getFd();
        };
        void wait() const {
            waitpid(_pid, nullptr, 0);
        };
        bool isAlive() const {
            int status;
            if (waitpid(_pid, &status, WNOHANG) == 0)
                return true;
            return false;
        };
    private:
        int _pid;
        UnixSocket _socket;
};


#endif /* !KITCHENPROCESS_HPP_ */
