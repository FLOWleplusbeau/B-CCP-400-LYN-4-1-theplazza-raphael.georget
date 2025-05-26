/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** UnixAddress
*/

#ifndef UNIXADDRESS_HPP_
#define UNIXADDRESS_HPP_

#include "ASocketAddress.hpp"
#include <sys/un.h>

class UnixAddress : public ASocketAddress {
    public:
        UnixAddress();
        explicit UnixAddress(const std::string& path);
        ~UnixAddress() override = default;
        sockaddr_storage toSockAddr() const override;
        std::string toString() const override;
        socklen_t getLength() const override;
        const std::string& getPath() const;
        void setPath(const std::string& path);
        
    private:
        std::string _path;
};

#endif /* !UNIXADDRESS_HPP_ */
