/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** Connection
*/

#ifndef CONNECTION_HPP_
#define CONNECTION_HPP_

#include "ISocket.hpp"
#include <memory>
#include "../MessageBuffer.hpp"

class Connection {
public:
    explicit Connection(std::unique_ptr<ISocket> socket)
        : _socket(std::move(socket)) {}
    
    virtual ~Connection() = default;

    virtual void onRead() = 0;
    virtual void onWrite() = 0;
    virtual void onClose() = 0;

    void sendBuffer(const std::vector<uint8_t>& data) {
        _outgoingBuffer.write(data);
    }
    
    ISocket& getSocket() const {
        return *_socket;
    }
    
    bool isAlive() const {
        return _alive;
    }
    
    void setAlive(bool alive) {
        _alive = alive;
    }
    
protected:
    std::unique_ptr<ISocket> _socket;
    bool _alive = true;
    MessageBuffer _incomingBuffer;
    MessageBuffer _outgoingBuffer;
};

#endif /* !CONNECTION_HPP_ */
