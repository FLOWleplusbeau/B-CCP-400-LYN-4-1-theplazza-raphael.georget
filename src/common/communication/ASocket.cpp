/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** ASocket
*/

#include "ASocket.hpp"
#include "ISocketAddress.hpp"

bool ASocket::connect(const ISocketAddress& addr) {
    auto sockAddr = addr.toSockAddr();
    sockaddr* sa = reinterpret_cast<sockaddr*>(&sockAddr);
    return ::connect(_fd, sa, addr.getLength()) == 0;
}

bool ASocket::bind(const ISocketAddress& addr) {
    auto sockAddr = addr.toSockAddr();
    sockaddr* sa = reinterpret_cast<sockaddr*>(&sockAddr);
    return ::bind(_fd, sa, addr.getLength()) == 0;
}

bool ASocket::listen(int backlog) {
    return ::listen(_fd, backlog) == 0;
}

std::unique_ptr<ISocket> ASocket::accept() {
    int clientFd = ::accept(_fd, nullptr, nullptr);
    if (clientFd < 0)
        return nullptr;
    return createSocketFromFd(clientFd);
}

ssize_t ASocket::send(const std::vector<uint8_t>& data) {
    if (data.empty())
        return 0;
    
    ssize_t sent = ::send(_fd, data.data(), data.size(), 0);
    return sent < 0 ? 0 : sent;
}

ssize_t ASocket::recv(std::vector<uint8_t>& buffer) {
    if (buffer.empty())
        return 0;
        
    ssize_t received = ::recv(_fd, buffer.data(), buffer.size(), 0);
    return received < 0 ? 0 : received;
}

bool ASocket::close() {
    if (_fd < 0)
        return false;
        
    bool result = ::close(_fd) == 0;
    if (result)
        _fd = -1;
    return result;
}

int ASocket::getFd() const {
    return _fd;
}

bool ASocket::setNonBlocking(bool nonBlocking) {
    int flags = fcntl(_fd, F_GETFL, 0);
    if (flags == -1)
        return false;
        
    if (nonBlocking)
        flags |= O_NONBLOCK;
    else
        flags &= ~O_NONBLOCK;
        
    return fcntl(_fd, F_SETFL, flags) != -1;
}
