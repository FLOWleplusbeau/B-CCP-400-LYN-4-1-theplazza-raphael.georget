/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** Logger
*/

#include <string>

#ifndef LOGGER_HPP_
    #define LOGGER_HPP_

class Logger {
    public:
        Logger();
        ~Logger();
        void log(const std::string &message);
    private:
        int _fileFd = -1;
};

#endif /* !LOGGER_HPP_ */
