/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** Socket
*/

#include "Socket.hpp"
#include <stdexcept>
#include <vector>
#include <unistd.h>
#include <cstring>
#include <sys/socket.h>
#include <sys/un.h>
#include <poll.h>

Socket::Socket() {
    this->_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (this->_fd < 0) {
        throw std::runtime_error("Unix socket creation error");
    }
}

Socket::Socket(int sock) : _fd(sock) {
    if (this->_fd < 0) {
        throw std::runtime_error("Invalid socket descriptor");
    }
}

Socket::~Socket() {
    this->closeSocket();
}

void Socket::connectToPath(const std::string &socketPath) {
    sockaddr_un serv_addr{};
    serv_addr.sun_family = AF_UNIX;
    
    if (socketPath.length() >= sizeof(serv_addr.sun_path)) {
        throw std::runtime_error("Socket path too long");
    }
    
    std::strncpy(serv_addr.sun_path, socketPath.c_str(), sizeof(serv_addr.sun_path) - 1);

    if (connect(this->_fd, reinterpret_cast<struct sockaddr *>(&serv_addr), sizeof(serv_addr)) < 0) {
        throw std::runtime_error("Connection to Unix socket failed");
    }
}

void Socket::bindToPath(const std::string &socketPath) {
    if (this->_fd < 0) {
        throw std::runtime_error("Invalid socket descriptor");
    }

    // Remove the socket file if it already exists
    unlink(socketPath.c_str());

    sockaddr_un addr{};
    addr.sun_family = AF_UNIX;
    
    if (socketPath.length() >= sizeof(addr.sun_path)) {
        throw std::runtime_error("Socket path too long");
    }
    
    std::strncpy(addr.sun_path, socketPath.c_str(), sizeof(addr.sun_path) - 1);

    if (bind(this->_fd, reinterpret_cast<struct sockaddr *>(&addr), sizeof(addr)) < 0) {
        perror("bind");
        throw std::runtime_error("Unix socket bind error");
    }
}

void Socket::startListening(int backlog) {
    if (listen(this->_fd, backlog) < 0) {
        throw std::runtime_error("Listen error");
    }
}

int Socket::getSocketFd() const {
    return this->_fd;
}

std::string Socket::receive(size_t bufferSize) {
    std::vector<char> buffer(bufferSize);
    ssize_t bytesRead = read(this->_fd, buffer.data(), bufferSize);
    if (bytesRead < 0) {
        throw std::runtime_error("Read error");
    }
    return std::string(buffer.data(), bytesRead);
}

void Socket::sendMessage(const std::string &message) {
    ssize_t bytesSent = write(this->_fd, message.c_str(), message.size());
    if (bytesSent < 0) {
        throw std::runtime_error("Send error");
    }
}

void Socket::closeSocket() {
    if (this->_fd >= 0) {
        close(this->_fd);
        this->_fd = -1;
    }
}

bool Socket::isReadable(int timeout_ms) const {
    struct pollfd pfd;
    pfd.fd = this->_fd;
    pfd.events = POLLIN;
    pfd.revents = 0;

    int ret = poll(&pfd, 1, timeout_ms);
    return ret > 0 && (pfd.revents & POLLIN);
}