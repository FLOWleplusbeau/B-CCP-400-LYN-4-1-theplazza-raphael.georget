/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** Poller
*/

#ifndef POLLER_HPP_
#define POLLER_HPP_

#include <vector>
#include <unordered_map>
#include <poll.h>

class Poller {
public:
    Poller() = default;
    ~Poller() = default;
    
    bool registerFd(int fd);
    bool unregisterFd(int fd);
    int poll(int timeoutMs);
    std::vector<int> getReadyReadFds() const;
    std::vector<int> getReadyWriteFds() const;
    bool isRegistered(int fd) const;
    void clear();

private:
    std::vector<pollfd> _fds;
    std::unordered_map<int, size_t> _fdToIndex;
};

#endif /* !POLLER_HPP_ */
