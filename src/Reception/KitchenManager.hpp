/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** KitchenManger
*/

#ifndef KITCHENMANAGER_HPP_
    #define KITCHENMANAGER_HPP_

#include <sys/socket.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdexcept>
#include <vector>
#include "../Kitchens/Kitchen.hpp"
#include "../common/ConnectionHandler.hpp"
#include "../common/DummyConnection.hpp"

class KitchenManager {
    public:
        void createKitchen() {
            pid_t pid = fork();
            int fds[2];

            if (socketpair(AF_UNIX, SOCK_STREAM, 0, fds) < 0)
                throw std::runtime_error("socketpair failed");
            if (pid == 0) {
                Kitchen kitchen(1, 3, 2000, fds[1]);
                kitchen.run();
                exit(0);
            } else if (pid > 0) {
                processes.push_back(pid);
                _connectionHandler.addConnection(std::make_unique<DummyConnection>(std::make_unique<UnixSocket>(fds[0])));
                std::string message = "Kitchen created";
                _connectionHandler.broadcast(std::vector<uint8_t>(message.begin(), message.end()));
            } else {
                throw std::runtime_error("fork failed");
            }
        }
    
        void waitAll() {
            for (const auto& proc : processes) {
                waitpid(proc, nullptr, 0);
            }
            processes.clear();
        }
    
        const std::vector<int> &getKitchens() const { return processes; }

    private:
        std::vector<int> processes;
        ConnectionHandler _connectionHandler;
};

#endif /* !KITCHENMANAGER_HPP_ */
