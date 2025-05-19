/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** serv
*/

#include "../../src/common/UnixSocket.hpp"
#include "../../src/common/UnixAddress.hpp"
#include "../../src/common/Poller.hpp"
#include "connection.hpp"
#include <iostream>
#include <memory>
#include <unistd.h>
#include <vector>

int main() {
    unlink(PATH_ADDRESS);
    UnixAddress address(PATH_ADDRESS);
    UnixSocket serverSocket;
    Poller poller;
    std::unique_ptr<ISocket> clientSocket = nullptr;
    
    if (!serverSocket.bind(address)) {
        perror("Failed to bind socket");
        return 1;
    }
    
    if (!serverSocket.listen(5)) {
        perror("Failed to listen on socket");
        return 1;
    }
    
    std::cout << "Server is listening on " << address.toString() << std::endl;

    if (!poller.registerFd(serverSocket.getFd())) {
        perror("Failed to register socket with poller");
        return 1;
    }
    
    time_t startTime = time(NULL);
    int timeout = 10;
    while (time(NULL) - startTime < timeout) {
        int pollResult = poller.poll(1000); // 1 second timeout
        if (pollResult < 0) {
            perror("Poll error");
            break;
        }
        if (pollResult == 0) {
            continue;
        }
        std::vector<int> readyFds = poller.getReadyReadFds();
        for (int fd : readyFds) {
            if (fd == serverSocket.getFd()) {
                clientSocket = serverSocket.accept();
                if (!clientSocket) {
                    perror("Failed to accept connection");
                    continue;
                }
                poller.registerFd(clientSocket->getFd());
                std::cout << "Client connected" << std::endl;
            } else {
                if (clientSocket && clientSocket->getFd() == fd) {
                    std::cout << "Client is ready to read" << std::endl;
                }
                std::vector<uint8_t> buffer(1024);
                ssize_t bytesRead = clientSocket->recv(buffer);
                if (bytesRead <= 0) {
                    std::cout << "Client disconnected" << std::endl;
                    poller.unregisterFd(clientSocket->getFd());
                    clientSocket->close();
                    continue;
                }
                std::cout << "Received data: " << std::string(buffer.begin(), buffer.begin() + bytesRead) << std::endl;
            }
        }
    }
    
    std::cout << "Server timeout after " << timeout << " seconds" << std::endl;
    
    return 0;
}