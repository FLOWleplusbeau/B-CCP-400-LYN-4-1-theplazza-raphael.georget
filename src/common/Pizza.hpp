/*
** EPITECH PROJECT, 2025
** plazza
** File description:
** plazza.hpp
*/

#ifndef PLAZZA_HPP
    #define PLAZZA_HPP

#include <cstdint>
#include <string>
#include <unordered_map>
#include "Ingredient.hpp"

enum PizzaType
{
    Regina = 1,
    Margarita = 2,
    Americana = 4,
    Fantasia = 8
};

enum PizzaSize
{
    S = 1 ,
    M = 2 ,
    L = 4 ,
    XL = 8 ,
    XXL = 16
};

typedef struct pizza_s {
    PizzaType type;
    PizzaSize size;
    int quantity;
} pizza_t;


class Pizza {
    public:
        Pizza(PizzaType t, PizzaSize s);
        ~Pizza();
        static Pizza unpack(uint8_t data);
        uint8_t pack() const;
        PizzaType getType() const;
        PizzaSize getSize() const;
        int getBaseBakingTime() const;
        std::unordered_map<Ingredient, int> getIngredients() const;
        std::string getTypeName() const;
        std::string getSizeName() const;
        std::string getOrderString() const;
        std::string toString() const;
    private:
        PizzaType _type;
        PizzaSize _size;
};

#endif //PLAZZA_HPP
