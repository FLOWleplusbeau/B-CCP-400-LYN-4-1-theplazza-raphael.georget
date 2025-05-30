/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** IngredientStock
*/

#ifndef INGREDIENTSTOCK_HPP_
    #define INGREDIENTSTOCK_HPP_

#include <mutex>
#include <condition_variable>
#include <unordered_map>
#include <string>
#include "../common/Ingredient.hpp"

class IngredientStock {
    public:
        IngredientStock();
        ~IngredientStock() = default;

        void restock();
        bool takeIngredients(std::unordered_map<Ingredient, int> ingredients);
        std::string getStock();
        bool hasEnoughIngredients(const std::unordered_map<Ingredient, int>& ingredients);
        void waitForIngredients(const std::unordered_map<Ingredient, int>& ingredients);
    private:
        void restockIngredient(Ingredient ingredient);
        void removeIngredient(Ingredient ingredient, int quantity);
        
        std::mutex _mutex;
        std::condition_variable _cv;
        std::unordered_map<Ingredient, int> _stock;
};

#endif /* !INGREDIENTSTOCK_HPP_ */
