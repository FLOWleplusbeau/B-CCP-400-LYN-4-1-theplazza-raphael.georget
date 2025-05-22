/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** DummyConnection
*/

#ifndef DUMMYCONNECTION_HPP_
    #define DUMMYCONNECTION_HPP_

#include "Connection.hpp"
#include "ISocket.hpp"
#include <memory>
#include <sys/types.h>

class DummyConnection : public Connection {
    public:
        DummyConnection(std::unique_ptr<ISocket> socket)
            : Connection(std::move(socket)) {}
        ~DummyConnection() override {};

        void onRead() override {
            std::vector<uint8_t> buffer;
            ssize_t size = _socket->recv(buffer);
            if (size <= 0)
                _alive = false;
        }
        void onWrite() override {};
        void onClose() override {};
};

#endif /* !DUMMYCONNECTION_HPP_ */
