/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** KitchenManager
*/

#ifndef KITCHENMANAGER_HPP_
#define KITCHENMANAGER_HPP_

#include <memory>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdexcept>
#include <vector>
#include <functional>
#include <map>
#include "../Kitchens/Kitchen.hpp"
#include "KitchenConnection.hpp"
#include "../common/communication/ConnectionHandler.hpp"
#include "../common/communication/UnixSocket.hpp"
#include "../common/Logger.hpp"
#include "../common/Pizza.hpp"

class KitchenManager {
    public:
        using StatusCallback = std::function<void(const std::string&)>;

        KitchenManager(int cookMul, int nbCooks, int restockMs, Logger &logger)
            : _cookMul(cookMul), _nbCooks(nbCooks), _restockMs(restockMs), _logger(logger), _nextCallbackId(0) {
            if (_cookMul <= 0 || _nbCooks <= 0 || _restockMs <= 0)
                throw std::invalid_argument("Invalid arguments");
        }
        ~KitchenManager() {};
        void dispatchPizza(const Pizza &pizza);
        void update();
        size_t getKitchenCount() const;
        void waitAll();
        void sendStatusRequest();
        int registerStatusCallback(StatusCallback callback);
        void unregisterStatusCallback(int callbackId);
        void notifyStatusCallbacks(const std::string& status);
    private:
        int createKitchen();
        int findAvailableKitchen();
    private:
        int _cookMul;
        int _nbCooks;
        int _restockMs;
        ConnectionHandler _connectionHandler;
        Logger &_logger;
        std::map<int, StatusCallback> _statusCallbacks;
        int _nextCallbackId;
};

#endif /* !KITCHENMANAGER_HPP_ */
