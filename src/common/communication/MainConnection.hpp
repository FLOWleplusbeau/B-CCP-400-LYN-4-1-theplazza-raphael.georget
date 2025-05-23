/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** MainConnection
*/

#ifndef MAINCONNECTION_HPP_
    #define MAINCONNECTION_HPP_

#include "Connection.hpp"
#include "ConnectionHandler.hpp"
#include "DummyConnection.hpp"
#include "ISocket.hpp"
#include <memory>


class MainConnection : public Connection {
    public:
        MainConnection(std::unique_ptr<ISocket> socket, ConnectionHandler &handler)
            : _handler(handler), Connection(std::move(socket)) {}
        ~MainConnection() override {};

        void onRead() override {
            std::cout << "Connection received" << std::endl;
            std::unique_ptr<ISocket> socket = this->_socket->accept();
            _handler.addConnection(std::make_unique<DummyConnection>(std::move(socket)));
        }
        void onWrite() override {};
        void onClose() override {};
    private:
        ConnectionHandler &_handler;
};

#endif /* !MAINCONNECTION_HPP_ */
