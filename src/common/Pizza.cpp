/*
** EPITECH PROJECT, 2025
** plazza
** File description:
** Pizza.cpp
*/

#include "Pizza.hpp"

Pizza::Pizza(PizzaType t, PizzaSize s) {
    data = pack(t, s);
}

uint8_t Pizza::pack(PizzaType type, PizzaSize size) const {
    return (static_cast<uint8_t>(type) << 4) | static_cast<uint8_t>(size);
}

PizzaType Pizza::getType() const {
    return static_cast<PizzaType>(data >> 4);
}

PizzaSize Pizza::getSize() const {
    return static_cast<PizzaSize>(data & 0x0F);
}

int Pizza::getBaseBakingTime() const {
    switch (getType()) {
        case Margarita: return 1;
        case Regina: return 2;
        case Americana: return 2;
        case Fantasia: return 4;
    }
    return 0;
}

std::vector<std::string> Pizza::getIngredients() const {
    switch (getType()) {
        case Margarita: return {"dough", "tomato", "gruyere"};
        case Regina: return {"dough", "tomato", "gruyere", "ham", "mushrooms"};
        case Americana: return {"dough", "tomato", "gruyere", "steak"};
        case Fantasia: return {"dough", "tomato", "eggplant", "goat cheese", "chief love"};
    }
    return {};
}

std::string Pizza::getTypeName() const {
    switch (getType()) {
        case Margarita: return "Margarita";
        case Regina: return "Regina";
        case Americana: return "Americana";
        case Fantasia: return "Fantasia";
    }
    return "Unknown";
}

std::string Pizza::getSizeName() const {
    switch (getSize()) {
        case S: return "S";
        case M: return "M";
        case L: return "L";
        case XL: return "XL";
        case XXL: return "XXL";
    }
    return "Unknown";
}

std::string Pizza::getOrderString() const {
    return "ORDER "
        + std::to_string(static_cast<int>(getType()))
        + " " + std::to_string(static_cast<int>(getSize()))
        + "\n";
}

std::string Pizza::toString() const {
    return getTypeName() + " (" + getSizeName() + ")";
}
