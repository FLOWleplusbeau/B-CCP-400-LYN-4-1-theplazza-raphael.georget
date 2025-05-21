/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** IngredientStock
*/

#ifndef INGREDIENTSTOCK_HPP_
    #define INGREDIENTSTOCK_HPP_

#include <mutex>
#include <unordered_map>
#include <string>
#include "../common/Ingredient.hpp"

class IngredientStock {
    public:
        IngredientStock() {
            for (int i = DOUGH; i <= GOATCHEESE; ++i) {
                _stock[static_cast<Ingredient>(i)] = 5;
            }
        };
        ~IngredientStock() {};

        void restock() {
            for (auto s: _stock) {
                restockIngredient(s.first);
            }
        }

        bool takeIngredients(std::unordered_map<Ingredient, int> ingredients) {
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

        std::string getStock() {
            std::string stock;
            for (auto s: _stock) {
                std::string line;
                line += toString(s.first) + ": ";
                line += std::to_string(s.second) + "\n";
                stock += line;
            }
            return stock;
        }
    private:
        void restockIngredient(Ingredient ingredient) {
            _stock[ingredient] += 1;
        }
        bool isIngredientAvailable(Ingredient ingredient, int quantity) {
            return _stock[ingredient] >= quantity;
        }
        void removeIngredient(Ingredient ingredient, int quantity) {
            _stock[ingredient] -= quantity;
        }
        std::mutex _mutex;
        std::unordered_map<Ingredient, int> _stock;
};


#endif /* !INGREDIENTSTOCK_HPP_ */
