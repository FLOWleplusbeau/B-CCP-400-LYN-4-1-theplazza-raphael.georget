/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** client
*/

#include "../../src/common/communication/UnixSocket.hpp"
#include "../../src/common/communication/UnixAddress.hpp"
#include "connection.hpp"
#include <iostream>
#include <thread>
#include <unistd.h>

int main() {
    UnixAddress address(PATH_ADDRESS);
    UnixSocket clientSocket;

    if (!clientSocket.connect(address)) {
        perror("Failed to connect to server");
        return 1;
    }

    std::cout << "Client connected to " << address.toString() << std::endl;

    // Send a message to the server
    // std::string message = "Hello, server!";
    // std::vector<uint8_t> data(message.begin(), message.end());
    // clientSocket.send(data);

    // Sleep for 2 seconds
    std::this_thread::sleep_for(std::chrono::seconds(2));
    return 0;
}