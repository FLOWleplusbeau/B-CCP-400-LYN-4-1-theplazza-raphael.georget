/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** UnixAddress
*/

#include "UnixAddress.hpp"
#include <cstring>

UnixAddress::UnixAddress() : _path("") {}

UnixAddress::UnixAddress(const std::string& path) : _path(path) {}

sockaddr_storage UnixAddress::toSockAddr() const {
    sockaddr_storage storage = createEmptyStorage();
    sockaddr_un* addr = reinterpret_cast<sockaddr_un*>(&storage);
    
    addr->sun_family = AF_UNIX;
    strncpy(addr->sun_path, _path.c_str(), sizeof(addr->sun_path) - 1);
    addr->sun_path[sizeof(addr->sun_path) - 1] = '\0';
    
    return storage;
}

std::string UnixAddress::toString() const {
    return "unix:" + _path;
}

socklen_t UnixAddress::getLength() const {
    return sizeof(sockaddr_un);
}

const std::string& UnixAddress::getPath() const {
    return _path;
}

void UnixAddress::setPath(const std::string& path) {
    _path = path;
}
