/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** UnixSocket
*/

#ifndef UNIXSOCKET_HPP_
#define UNIXSOCKET_HPP_

#include "ASocket.hpp"
#include <sys/socket.h>
#include <sys/un.h>

class UnixSocket : public ASocket {
    public:
        UnixSocket();
        explicit UnixSocket(int fd);
        ~UnixSocket() override;
    protected:
        std::unique_ptr<ISocket> createSocketFromFd(int fd) override;
};

#endif /* !UNIXSOCKET_HPP_ */
