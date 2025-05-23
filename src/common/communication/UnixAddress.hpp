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
        UnixAddress() : _path("") {}
        explicit UnixAddress(const std::string& path) : _path(path) {}
        ~UnixAddress() override = default;
        sockaddr_storage toSockAddr() const override {
            sockaddr_storage storage = createEmptyStorage();
            sockaddr_un* addr = reinterpret_cast<sockaddr_un*>(&storage);
            
            addr->sun_family = AF_UNIX;
            strncpy(addr->sun_path, _path.c_str(), sizeof(addr->sun_path) - 1);
            addr->sun_path[sizeof(addr->sun_path) - 1] = '\0';
            
            return storage;
        }
        std::string toString() const override {
            return "unix:" + _path;
        }
        socklen_t getLength() const override {
            return sizeof(sockaddr_un);
        }
        const std::string& getPath() const {
            return _path;
        }
        void setPath(const std::string& path) {
            _path = path;
        }
        
    private:
        std::string _path;
};

#endif /* !UNIXADDRESS_HPP_ */
