/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** Ingredient
*/

#ifndef INGREDIENT_HPP_
    #define INGREDIENT_HPP_

#include <string>

enum Ingredient {
    DOUGH,
    TOMATO,
    GRUYERE,
    HAM,
    STEAK,
    MUSHROOM,
    EGGPLANT,
    GOATCHEESE,
    CHIEFLOVE,
};

std::string toString(Ingredient ing);

#endif /* !INGREDIENT_HPP_ */
