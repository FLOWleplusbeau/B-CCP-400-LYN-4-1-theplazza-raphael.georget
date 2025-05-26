/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** Logger.cpp
*/

#include "Logger.hpp"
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
    std::string string = message + "\n";

    if (_fileFd != -1) {
        write(_fileFd, string.c_str(), string.size());
    }
    write(STDOUT_FILENO, string.c_str(), string.size());
}
