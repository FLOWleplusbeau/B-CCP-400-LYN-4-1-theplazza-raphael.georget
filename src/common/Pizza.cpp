/*
** EPITECH PROJECT, 2025
** plazza
** File description:
** Pizza.cpp
*/

#include "Pizza.hpp"

Pizza::Pizza(PizzaType t, PizzaSize s): _type(t), _size(s) {}
Pizza::~Pizza() {}

uint8_t Pizza::pack() const {
    return (static_cast<uint8_t>(_type) << 4) | static_cast<uint8_t>(_size);
}

Pizza Pizza::unpack(uint8_t data) {
    PizzaType type = static_cast<PizzaType>(data >> 4);
    PizzaSize size = static_cast<PizzaSize>(data & 0x0F);
    return Pizza(type, size);
}

PizzaType Pizza::getType() const {
    return _type;
}

PizzaSize Pizza::getSize() const {
    return _size;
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

std::unordered_map<Ingredient, int> Pizza::getIngredients() const {
    switch (getType()) {
        case Margarita: return {{DOUGH, 1}, {TOMATO, 1}, {GRUYERE, 1}};
        case Regina: return {{DOUGH, 1}, {TOMATO, 1}, {GRUYERE, 1}, {HAM, 1}, {MUSHROOM, 1}};
        case Americana: return {{DOUGH, 1}, {TOMATO, 1}, {GRUYERE, 1}, {STEAK, 1}};
        case Fantasia: return {{DOUGH, 1}, {TOMATO, 1}, {EGGPLANT, 1}, {GOATCHEESE, 1}, {CHIEFLOVE, 1}};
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
        + std::to_string(static_cast<int>(pack()))
        // + " " + std::to_string(static_cast<int>(getSize()))
        + "\n";
}

std::string Pizza::toString() const {
    return getTypeName() + " (" + getSizeName() + ")";
}
