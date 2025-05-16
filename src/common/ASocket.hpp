/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** ASocket
*/

#ifndef ASOCKET_HPP_
#define ASOCKET_HPP_

#include "ISocket.hpp"
#include "ISocketAddress.hpp"
#include <unistd.h>
#include <fcntl.h>

class ASocket : public ISocket {
    public:
        ASocket() : _fd(-1) {}
        explicit ASocket(int fd) : _fd(fd) {}
        virtual ~ASocket() = default;
        
        bool connect(const ISocketAddress& addr) override {
            auto sockAddr = addr.toSockAddr();
            sockaddr* sa = reinterpret_cast<sockaddr*>(&sockAddr);
            return ::connect(_fd, sa, addr.getLength()) == 0;
        }
        
        bool bind(const ISocketAddress& addr) override {
            auto sockAddr = addr.toSockAddr();
            sockaddr* sa = reinterpret_cast<sockaddr*>(&sockAddr);
            return ::bind(_fd, sa, addr.getLength()) == 0;
        }
        
        bool listen(int backlog) override {
            return ::listen(_fd, backlog) == 0;
        }
        
        std::unique_ptr<ISocket> accept() override {
            int clientFd = ::accept(_fd, nullptr, nullptr);
            if (clientFd < 0)
                return nullptr;
            return createSocketFromFd(clientFd);
        }
        
        size_t send(const std::vector<uint8_t>& data) override {
            if (data.empty())
                return 0;
            
            ssize_t sent = ::send(_fd, data.data(), data.size(), 0);
            return sent < 0 ? 0 : static_cast<size_t>(sent);
        }
        
        size_t recv(std::vector<uint8_t>& buffer) override {
            if (buffer.empty())
                return 0;
                
            ssize_t received = ::recv(_fd, buffer.data(), buffer.size(), 0);
            return received < 0 ? 0 : static_cast<size_t>(received);
        }
        
        bool close() override {
            if (_fd < 0)
                return false;
                
            bool result = ::close(_fd) == 0;
            if (result)
                _fd = -1;
            return result;
        }
        
        int getFd() const override {
            return _fd;
        }
        
        bool setNonBlocking(bool nonBlocking = true) {
            int flags = fcntl(_fd, F_GETFL, 0);
            if (flags == -1)
                return false;
                
            if (nonBlocking)
                flags |= O_NONBLOCK;
            else
                flags &= ~O_NONBLOCK;
                
            return fcntl(_fd, F_SETFL, flags) != -1;
        }
        
    protected:
        int _fd;
        
        virtual std::unique_ptr<ISocket> createSocketFromFd(int fd) = 0;
};

#endif /* !ASOCKET_HPP_ */
