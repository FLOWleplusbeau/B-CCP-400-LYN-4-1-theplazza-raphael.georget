/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** KitchenConnection
*/

#ifndef KITCHENCONNECTION_HPP_
#define KITCHENCONNECTION_HPP_

#include "../common/communication/Connection.hpp"
#include "../common/Pizza.hpp"
#include "../common/Logger.hpp"
#include "../common/MessageBuffer.hpp"
#include <sys/wait.h>
#include <memory>

class KitchenConnection : public Connection {
public:
    KitchenConnection(std::unique_ptr<ISocket> socket, int pid, Logger &logger);
    ~KitchenConnection() override;

    // Process management
    int getPid() const { return _pid; }
    bool isAlive() const;
    void wait() const;
    
    // Communication
    void sendPizza(const Pizza &pizza);
    
    // Connection interface
    void onRead() override;
    void onWrite() override;
    void onClose() override;

private:
    int _pid;
    Logger &_logger;
    MessageBuffer _incomingBuffer;
    MessageBuffer _outgoingBuffer;
    std::string _partialMessage;
};

#endif /* !KITCHENCONNECTION_HPP_ */
