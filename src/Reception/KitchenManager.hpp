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
#include "KitchenProcess.hpp"
#include "../common/communication/ConnectionHandler.hpp"
#include "../common/communication/DummyConnection.hpp"
#include "../common/Logger.hpp"


class KitchenManager {
    public:
        KitchenManager(int cookMul, int nbCooks, int restockMs, Logger &logger)
            : _cookMul(cookMul), _nbCooks(nbCooks), _restockMs(restockMs), _logger(logger) {
            if (_cookMul <= 0 || _nbCooks <= 0 || _restockMs <= 0)
                throw std::invalid_argument("Invalid arguments");
        }
        ~KitchenManager() {
            waitAll();
        }
        KitchenProcess &createKitchen() {
            int fds[2];
            if (socketpair(AF_UNIX, SOCK_STREAM, 0, fds) < 0)
                throw std::runtime_error("socketpair failed");
            pid_t pid = fork();
            if (pid == 0) {
                close(fds[0]);
                Kitchen kitchen(_cookMul, _nbCooks, _restockMs, fds[1]);
                kitchen.run();
                exit(0);
            } else if (pid > 0) {
                close(fds[1]);
                _processes.emplace_back(pid, fds[0]);
                _connectionHandler.addConnection(std::make_unique<DummyConnection>(std::make_unique<UnixSocket>(fds[0])));
                return _processes.back();
            } else {
                throw std::runtime_error("fork failed");
            }
        }

        void dispatchPizza(const Pizza &pizza) {
            // for (const auto &proc : _processes) {
            //     if (proc == pizza.getKitchenId()) {
            //         _connectionHandler.sendPizza(pizza);
            //         return;
            //     }
            // }
            KitchenProcess &process = createKitchen();
            _logger.log("Dispatching pizza to new kitchen process");
            process.sendPizza(pizza);
        }
    
        void waitAll() {
            for (const auto &proc : _processes) {
                proc.wait();
            }
            _processes.clear();
        }

        void clear() {
            for (auto it = _processes.begin(); it != _processes.end();) {
                if (!it->isAlive()) {
                    it->wait();
                    it = _processes.erase(it);
                } else {
                    ++it;
                }
            }
        }

    private:
        int _cookMul;
        int _nbCooks;
        int _restockMs;
        Logger &_logger;
        std::vector<KitchenProcess> _processes;
        ConnectionHandler _connectionHandler;
};

#endif /* !KITCHENMANAGER_HPP_ */
