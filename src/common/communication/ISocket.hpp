/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** ISocket
*/

#ifndef ISOCKET_HPP_
#define ISOCKET_HPP_

#include <memory>
#include <vector>
#include <cstdint>
#include <sys/socket.h>

class ISocketAddress;

class ISocket {
    public:
        virtual ~ISocket() = default;
        virtual bool connect(const ISocketAddress& addr) = 0;
        virtual bool bind(const ISocketAddress& addr) = 0;
        virtual bool listen(int backlog) = 0;
        virtual std::unique_ptr<ISocket> accept() = 0;
        virtual ssize_t send(const std::vector<uint8_t>& data) = 0;
        virtual ssize_t recv(std::vector<uint8_t>& buffer) = 0;
        virtual bool close() = 0;
        virtual int getFd() const = 0;
};

#endif /* !ISOCKET_HPP_ */
