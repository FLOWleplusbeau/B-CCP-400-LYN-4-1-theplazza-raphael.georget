/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** KitchenManager
*/

#include "KitchenManager.hpp"
#include "KitchenConnection.hpp"
#include "../Kitchens/Kitchen.hpp"

void KitchenManager::dispatchPizza(const Pizza &pizza)
{
    int kitchenFd = -1;

    kitchenFd = findAvailableKitchen();
    if (kitchenFd == -1) {
        kitchenFd = createKitchen();
        if (kitchenFd == -1) {
            throw std::runtime_error("Failed to create a new kitchen");
        }
    }
    _connectionHandler.sendPizza(kitchenFd, pizza);
    _logger.log("Pizza " + pizza.toString() + " dispatched to kitchen " + std::to_string(kitchenFd) + ".");
}

void KitchenManager::update()
{
    size_t beforeCount = _connectionHandler.getConnections().size();
    _connectionHandler.poll(0);
    _connectionHandler.handleRead();
    _connectionHandler.handleWrite();
    _connectionHandler.cleanDeadConnections();
    size_t afterCount = _connectionHandler.getConnections().size();

    if (beforeCount > 0 && afterCount == 0) {
        notifyStatusCallbacks("\033[1;33mAll kitchens have closed 🏁\033[0m");
    } else if (beforeCount > afterCount && beforeCount > 0) {
        std::string message = "\033[1;36mKitchen closed. " +
            std::to_string(afterCount) + " active kitchen" + (afterCount > 1 ? "s" : "") + " remaining 🔄\033[0m";
        notifyStatusCallbacks(message);
    }
}

size_t KitchenManager::getKitchenCount() const
{
    return _connectionHandler.getConnections().size();
}

int KitchenManager::createKitchen()
{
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
        auto kitchen = std::make_unique<KitchenConnection>(
            std::make_unique<UnixSocket>(fds[0]), 
            pid,
            _nbCooks * 2,
            _logger
        );
        _logger.log("Kitchen " + std::to_string(pid) + " opened.");
        return _connectionHandler.addConnection(std::move(kitchen));
    } else {
        close(fds[0]);
        close(fds[1]);
        throw std::runtime_error("fork failed");
    }
}

int KitchenManager::findAvailableKitchen()
{
    int highestAvailability = 0;
    int availableKitchenFd = -1;

    auto& connections = _connectionHandler.getConnections();
    for (const auto& pair : connections) {
        if (pair.second && pair.second->isAlive()) {
            if (pair.second->getAvailability() > highestAvailability) {
                highestAvailability = pair.second->getAvailability();
                availableKitchenFd = pair.first;
            }
        }
    }
    return availableKitchenFd;
}

void KitchenManager::waitAll()
{
    auto& connections = _connectionHandler.getConnections();
    for (const auto& pair : connections) {
        auto kitchenConn = dynamic_cast<KitchenConnection*>(pair.second.get());
        if (kitchenConn && kitchenConn->isAlive()) {
            kitchenConn->wait();
        }
    }
    if (connections.empty()) {
        notifyStatusCallbacks("All kitchens have closed.");
    }
}

void KitchenManager::sendStatusRequest() {
    std::string message = "STATUS\n";
    std::vector<uint8_t> data(message.begin(), message.end());

    const auto& connections = _connectionHandler.getConnections();
    if (connections.empty()) {
        _logger.log("No kitchens to query status from.");
        return;
    }
    for (const auto& [fd, connection] : connections) {
        _connectionHandler.sendBuffer(fd, data);
        _logger.log("Status request sent to kitchen with socket " + std::to_string(fd));
    }
}

int KitchenManager::registerStatusCallback(StatusCallback callback) {
    int id = _nextCallbackId++;
    _statusCallbacks[id] = std::move(callback);
    return id;
}

void KitchenManager::unregisterStatusCallback(int callbackId) {
    _statusCallbacks.erase(callbackId);
}

void KitchenManager::notifyStatusCallbacks(const std::string& status) {
    for (const auto& [id, callback] : _statusCallbacks) {
        callback(status);
    }
}
