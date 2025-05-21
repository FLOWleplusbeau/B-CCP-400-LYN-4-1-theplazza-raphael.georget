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
};

inline std::string toString(Ingredient ing) {
    switch(ing) {
        case Ingredient::DOUGH: return "Dough";
        case Ingredient::TOMATO: return "Tomato";
        case Ingredient::GRUYERE: return "Gruyere";
        case Ingredient::HAM: return "Ham";
        case Ingredient::STEAK: return "Steak";
        case Ingredient::MUSHROOM: return "Mushroom";
        case Ingredient::EGGPLANT: return "Eggplant";
        case Ingredient::GOATCHEESE: return "Goat Cheese";
        default: return "Unknown";
    }
}


#endif /* !INGREDIENT_HPP_ */
