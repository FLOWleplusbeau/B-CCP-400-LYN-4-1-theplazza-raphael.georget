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
#include <vector>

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
        Pizza(PizzaType t, PizzaSize s) {
            data = pack(t, s);
        }

        uint8_t pack(PizzaType type, PizzaSize size) const {
            return (static_cast<uint8_t>(type) << 4) | static_cast<uint8_t>(size);
        }

        PizzaType getType() const {
            return static_cast<PizzaType>(data >> 4);
        };

        PizzaSize getSize() const {
            return static_cast<PizzaSize>(data & 0x0F);
        };

        int getBaseBakingTime() const {
            switch (getType()) {
                case Margarita: return 1;
                case Regina: return 2;
                case Americana: return 2;
                case Fantasia: return 4;
            }
            return 0;
        }

        std::vector<std::string> getIngredients() const {
            switch (getType()) {
                case Margarita: return {"dough", "tomato", "gruyere"};
                case Regina: return {"dough", "tomato", "gruyere", "ham", "mushrooms"};
                case Americana: return {"dough", "tomato", "gruyere", "steak"};
                case Fantasia: return {"dough", "tomato", "eggplant", "goat cheese", "chief love"};
            }
            return {};
        }
    private:
        uint8_t data;
};


#endif //PLAZZA_HPP
