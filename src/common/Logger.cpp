/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** Logger.cpp
*/

#include "Logger.hpp"
#include <ctime>
#include <chrono>
#include <fcntl.h>
#include <unistd.h>

Logger::Logger() {
    _fileFd = open("plazza.log", O_WRONLY | O_CREAT | O_TRUNC, 0644);
}

Logger::~Logger() {
    if (_fileFd != -1) {
        close(_fileFd);
    }
}
void Logger::log(const std::string &message) {
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    char buffer[20];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", std::localtime(&time_t));
    std::string timestamp = "\033[90m[" + std::string(buffer) + "]\033[0m ";
    std::string string = timestamp + message + "\n";

    if (_fileFd != -1) {
        write(_fileFd, string.c_str(), string.size());
    }
    write(STDOUT_FILENO, string.c_str(), string.size());
}
