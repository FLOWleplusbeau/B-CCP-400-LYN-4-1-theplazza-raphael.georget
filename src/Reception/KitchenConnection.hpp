/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** KitchenConnection
*/

#ifndef KITCHENCONNECTION_HPP_
#define KITCHENCONNECTION_HPP_

#include "../common/communication/Connection.hpp"

class KitchenConnection : public Connection {
    public:
        KitchenConnection(std::unique_ptr<ISocket> socket)
            : Connection(std::move(socket)) {}
        ~KitchenConnection() override {};

        void onRead() override {
            std::vector<uint8_t> buffer;
            ssize_t size = _socket->recv(buffer);
            if (size <= 0) {
                _alive = false;
            }
        }
        void onWrite() override {};
        void onClose() override {};
};

#endif /* !KITCHENCONNECTION_HPP_ */
