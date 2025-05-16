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
    
    bool registerFd(int fd) {
        if (fd < 0 || _fdToIndex.find(fd) != _fdToIndex.end())
            return false;
            
        pollfd pfd;
        pfd.fd = fd;
        pfd.events = POLLIN | POLLOUT;
        pfd.revents = 0;
        
        _fds.push_back(pfd);
        _fdToIndex[fd] = _fds.size() - 1;
        return true;
    }
    
    bool unregisterFd(int fd) {
        auto it = _fdToIndex.find(fd);
        if (it == _fdToIndex.end())
            return false;
            
        size_t index = it->second;
        size_t lastIndex = _fds.size() - 1;
        
        if (index != lastIndex) {
            // Move the last element to the position of the removed element
            _fds[index] = _fds[lastIndex];
            _fdToIndex[_fds[index].fd] = index;
        }
        
        // Remove the last element
        _fds.pop_back();
        _fdToIndex.erase(it);
        return true;
    }
    
    int poll(int timeoutMs) {
        if (_fds.empty())
            return 0;
            
        int result = ::poll(_fds.data(), _fds.size(), timeoutMs);
        return result;
    }
    
    std::vector<int> getReadyReadFds() const {
        std::vector<int> readyFds;
        
        for (const auto& pfd : _fds) {
            if (pfd.revents & (POLLIN | POLLHUP | POLLERR))
                readyFds.push_back(pfd.fd);
        }
        
        return readyFds;
    }
    
    std::vector<int> getReadyWriteFds() const {
        std::vector<int> readyFds;
        
        for (const auto& pfd : _fds) {
            if (pfd.revents & POLLOUT)
                readyFds.push_back(pfd.fd);
        }
        
        return readyFds;
    }
    
    bool isRegistered(int fd) const {
        return _fdToIndex.find(fd) != _fdToIndex.end();
    }
    
    void clear() {
        _fds.clear();
        _fdToIndex.clear();
    }

private:
    std::vector<pollfd> _fds;
    std::unordered_map<int, size_t> _fdToIndex;
};

#endif /* !POLLER_HPP_ */
