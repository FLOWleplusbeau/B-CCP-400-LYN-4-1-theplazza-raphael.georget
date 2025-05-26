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
        
        bool connect(const ISocketAddress& addr) override;
        bool bind(const ISocketAddress& addr) override;
        bool listen(int backlog) override;
        std::unique_ptr<ISocket> accept() override;
        ssize_t send(const std::vector<uint8_t>& data) override;
        ssize_t recv(std::vector<uint8_t>& buffer) override;
        bool close() override;
        int getFd() const override;
        bool setNonBlocking(bool nonBlocking = true);
        
    protected:
        int _fd;
        virtual std::unique_ptr<ISocket> createSocketFromFd(int fd) = 0;
};

#endif /* !ASOCKET_HPP_ */
