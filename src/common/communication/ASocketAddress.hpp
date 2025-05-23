/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** ASocketAddress
*/

#ifndef ASOCKETADDRESS_HPP_
#define ASOCKETADDRESS_HPP_

#include "ISocketAddress.hpp"
#include <cstring>


class ASocketAddress : public ISocketAddress {
    public:
        ASocketAddress() = default;
        virtual ~ASocketAddress() = default;
        virtual sockaddr_storage toSockAddr() const override = 0;
        virtual std::string toString() const override = 0;
        virtual socklen_t getLength() const override = 0;

    protected:
        sockaddr_storage createEmptyStorage() const {
            sockaddr_storage storage;
            std::memset(&storage, 0, sizeof(storage));
            return storage;
        }
};

#endif /* !ASOCKETADDRESS_HPP_ */
