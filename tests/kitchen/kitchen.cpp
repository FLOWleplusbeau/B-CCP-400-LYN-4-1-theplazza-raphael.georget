/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** kitchen
*/

#include "../../src/Kitchens/Kitchen.hpp"

int main()
{
    Kitchen kitchen(1, 1, 2000, 0);
    kitchen.run();
    std::cout << "Kitchen is dead..." << std::endl;
    return 0;
}