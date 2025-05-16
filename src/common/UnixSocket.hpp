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
        UnixSocket() {
            _fd = socket(AF_UNIX, SOCK_STREAM, 0);
        }
        explicit UnixSocket(int fd) : ASocket(fd) {}
        ~UnixSocket() override {
            if (_fd >= 0)
                close();
        }
    // protected:
    //     std::unique_ptr<ISocket> createSocketFromFd(int fd) override {
    //         return std::make_unique<UnixSocket>(fd);
    //     }
};

#endif /* !UNIXSOCKET_HPP_ */
