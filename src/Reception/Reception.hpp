/*
** EPITECH PROJECT, 2025
** plazza
** File description:
** Reception.hpp
*/
#ifndef RECEPTION_HPP
    #define RECEPTION_HPP
    #include <iostream>
    #include <string>

namespace plazza {
    class Reception {
    public:
        Reception(int multiplier, int number, int time);
        ~Reception() = default;
    private:
        void init_shell();
    private:
        int     _multiplier;
        int     _number;
        int     _time;
    };
}



#endif // RECEPTION_HPP
