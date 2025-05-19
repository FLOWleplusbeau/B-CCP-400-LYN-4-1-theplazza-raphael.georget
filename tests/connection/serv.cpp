/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** serv
*/

#include "../../src/common/UnixSocket.hpp"
#include "../../src/common/UnixAddress.hpp"
#include "../../src/common/ConnectionHandler.hpp"
#include "../../src/common/MainConnection.hpp"
#include "connection.hpp"
#include <iostream>
#include <memory>
#include <unistd.h>

int main() {
    unlink(PATH_ADDRESS);
    UnixAddress address(PATH_ADDRESS);
    UnixSocket serverSocket;
    ConnectionHandler handler;

    std::unique_ptr<ISocket> clientSocket = nullptr;
    
    if (!serverSocket.bind(address)) {
        perror("Failed to bind socket");
        return 1;
    }
    
    if (!serverSocket.listen(5)) {
        perror("Failed to listen on socket");
        return 1;
    }

    // Create a unique_ptr to a socket that wraps serverSocket
    std::unique_ptr<ISocket> socketPtr = std::make_unique<UnixSocket>(std::move(serverSocket));
    handler.addConnection(std::make_unique<MainConnection>(std::move(socketPtr), handler));

    // However, this would invalidate serverSocket for later use!
    
    std::cout << "Server is listening on " << address.toString() << std::endl;

    
    time_t startTime = time(NULL);
    int timeout = 10;
    while (time(NULL) - startTime < timeout) {
        handler.poll(0);
        handler.handleRead();
    }
    
    std::cout << "Server timeout after " << timeout << " seconds" << std::endl;
    
    return 0;
}