/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** UnixSocket
*/

#include "UnixSocket.hpp"

UnixSocket::UnixSocket() {
    _fd = socket(AF_UNIX, SOCK_STREAM, 0);
}

UnixSocket::UnixSocket(int fd) : ASocket(fd) {}

UnixSocket::~UnixSocket() {
    if (_fd >= 0)
        close();
}

std::unique_ptr<ISocket> UnixSocket::createSocketFromFd(int fd) {
    return std::make_unique<UnixSocket>(fd);
}
