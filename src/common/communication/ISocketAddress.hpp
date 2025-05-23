/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** ISocketAddress
*/

#ifndef ISOCKETADDRESS_HPP_
#define ISOCKETADDRESS_HPP_

#include <string>
#include <sys/socket.h>


class ISocketAddress {
    public:
        virtual ~ISocketAddress() = default;
        virtual sockaddr_storage toSockAddr() const = 0;
        virtual std::string toString() const = 0;
        virtual socklen_t getLength() const = 0;
};

#endif /* !ISOCKETADDRESS_HPP_ */
