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
    {
        std::unique_lock<std::mutex> lock(_mutex);
        for (auto s: _stock) {
            restockIngredient(s.first);
        }
    }
    _cv.notify_all();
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

void IngredientStock::waitForIngredients(const std::unordered_map<Ingredient, int>& ingredients) {
    std::unique_lock<std::mutex> lock(_mutex);
    _cv.wait(lock, [this, &ingredients]() {
        return hasEnoughIngredients(ingredients);
    });
}

bool IngredientStock::hasEnoughIngredients(const std::unordered_map<Ingredient, int>& ingredients) {
    for (const auto& ingredient : ingredients) {
        if (_stock.at(ingredient.first) < ingredient.second)
            return false;
    }
    return true;
}

void IngredientStock::restockIngredient(Ingredient ingredient) {
    _stock[ingredient] += 1;
}

void IngredientStock::removeIngredient(Ingredient ingredient, int quantity) {
    _stock[ingredient] -= quantity;
}
