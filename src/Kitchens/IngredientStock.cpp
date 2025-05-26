/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** IngredientStock
*/

#include "IngredientStock.hpp"

IngredientStock::IngredientStock() {
    for (int i = DOUGH; i <= GOATCHEESE; ++i) {
        _stock[static_cast<Ingredient>(i)] = 5;
    }
}

void IngredientStock::restock() {
    for (auto s: _stock) {
        restockIngredient(s.first);
    }
}

bool IngredientStock::takeIngredients(std::unordered_map<Ingredient, int> ingredients) {
    std::unique_lock<std::mutex> lock(_mutex);
    for (auto s: ingredients) {
        if (_stock[s.first] < s.second)
            return false;
    }
    for (auto s: ingredients) {
        removeIngredient(s.first, s.second);
    }
    return true;
}

std::string IngredientStock::getStock() {
    std::string stock;
    for (auto s: _stock) {
        std::string line;
        line += toString(s.first) + ": ";
        line += std::to_string(s.second) + "\n";
        stock += line;
    }
    return stock;
}

void IngredientStock::restockIngredient(Ingredient ingredient) {
    _stock[ingredient] += 1;
}

bool IngredientStock::isIngredientAvailable(Ingredient ingredient, int quantity) {
    return _stock[ingredient] >= quantity;
}

void IngredientStock::removeIngredient(Ingredient ingredient, int quantity) {
    _stock[ingredient] -= quantity;
}
