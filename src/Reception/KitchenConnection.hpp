/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** KitchenConnection
*/

#ifndef KITCHENCONNECTION_HPP_
#define KITCHENCONNECTION_HPP_

#include "../common/communication/Connection.hpp"
#include "../common/Logger.hpp"

class KitchenConnection : public Connection {
    public:
        KitchenConnection(std::unique_ptr<ISocket> socket, int pid, Logger &logger);
        ~KitchenConnection() override;

        void onRead() override;
        void onWrite() override;
        void onClose() override;
    private:
        int _pid;
        Logger &_logger;
};

#endif /* !KITCHENCONNECTION_HPP_ */
