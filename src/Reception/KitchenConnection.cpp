/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** KitchenConnection
*/

#include "KitchenConnection.hpp"
#include <iostream>
#include <string>
#include <sys/wait.h>
#include <signal.h>
#include <unistd.h>


KitchenConnection::KitchenConnection(std::unique_ptr<ISocket> socket, int pid, int availability, Logger &logger)
    : Connection(std::move(socket)), _pid(pid), _availability(availability), _logger(logger)
{
}

KitchenConnection::~KitchenConnection()
{
    if (isAlive()) {
        waitpid(_pid, nullptr, 0);
    }
}

int KitchenConnection::getPid() const
{
    return _pid;
}

bool KitchenConnection::isAlive() const
{
    int status;
    pid_t result = waitpid(_pid, &status, WNOHANG);
    return result == 0; // Process still running
}

void KitchenConnection::wait() const
{
    int status;
    waitpid(_pid, &status, 0);
}

void KitchenConnection::sendPizza(const Pizza &pizza)
{
    std::string message = pizza.getOrderString();
    std::vector<uint8_t> data(message.begin(), message.end());
    _outgoingBuffer.write(data);
    _availability -= 1;
}

int KitchenConnection::getAvailability() const
{
    return _availability;
}

void KitchenConnection::onRead()
{
    std::vector<uint8_t> buffer(1024);
    ssize_t size = _socket->recv(buffer);
    if (size < 0) {
        std::cerr << "Error reading from socket" << std::endl;
        _alive = false;
        return;
    }

    if (size == 0) {
        _alive = false;
        return;
    }
    
    buffer.resize(size);
    std::string data(buffer.begin(), buffer.end());
    
    _partialMessage += data;
    
    size_t pos = 0;
    while ((pos = _partialMessage.find('\n')) != std::string::npos) {
        std::string message = _partialMessage.substr(0, pos);
        std::string firstWord = message.substr(0, message.find(' '));
        if (firstWord == "FINISHED") {
            _availability += 1;
            _logger.log("Kitchen " + std::to_string(_pid) + ": " + message);
        } else if (firstWord == "AVAILABILITY") {
            try {
                _availability = std::stoi(message.substr(message.find(' ') + 1));
                _logger.log("Kitchen " + std::to_string(_pid) + " availability updated: " + std::to_string(_availability));
            } catch (const std::invalid_argument &e) {
                _logger.log("Kitchen " + std::to_string(_pid) + ": Invalid availability message: " + message);
            }
        } else {
            _logger.log("Kitchen " + std::to_string(_pid) + ": " + message);
        }
        _partialMessage.erase(0, pos + 1);
    }
}

void KitchenConnection::onWrite()
{
    if (_outgoingBuffer.hasMessages()) {
        auto messages = _outgoingBuffer.read();
        for (const auto &message : messages) {
            std::vector<uint8_t> buffer(message.begin(), message.end());
            _socket->send(buffer);
        }
    }
}

void KitchenConnection::onClose()
{
    _logger.log("Kitchen " + std::to_string(_pid) + " closed.");
    if (isAlive()) {
        kill(_pid, SIGTERM);
    }
}
