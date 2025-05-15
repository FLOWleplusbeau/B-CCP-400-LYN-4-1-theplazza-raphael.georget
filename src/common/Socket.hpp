/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** Socket
*/

#ifndef SOCKET_HPP_
    #define SOCKET_HPP_

    #include <sys/socket.h>
    #include <arpa/inet.h>
    #include <netinet/in.h>
    #include <unistd.h>
    #include <string>

class Socket {
    public:
        Socket();
        Socket(int fd);
        ~Socket();
        void connectToPath(const std::string &socketPath);
        void bindToPath(const std::string &socketPath);
        void startListening(int backlog);
        int getSocketFd() const;
        std::string receive(size_t bufferSize = 1024);
        void sendMessage(const std::string &message);
        void closeSocket();
        bool isReadable(int timeout = 0) const;
    private:
        int _fd = -1;
        sockaddr_in addr{};
};

#endif /* !SOCKET_HPP_ */
