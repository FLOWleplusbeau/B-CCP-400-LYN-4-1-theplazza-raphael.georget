/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** stock
*/

#include "../../src/Kitchens/IngredientStock.hpp"
#include <iostream>

int main() {
    // Create an instance of IngredientStock
    IngredientStock stock;

    // Print the initial stock
    std::cout << "Initial stock: \n" << stock.getStock() << std::endl;

    // Take some ingredients
    std::unordered_map<Ingredient, int> ingredientsToTake = {
        {DOUGH, 6},
        {TOMATO, 1},
        {GRUYERE, 1}
    };

    if (stock.takeIngredients(ingredientsToTake)) {
        std::cout << "Ingredients taken successfully." << std::endl;
    } else {
        std::cout << "Not enough ingredients." << std::endl;
    }

    // Print the stock after taking ingredients
    std::cout << "Stock after taking ingredients: \n" << stock.getStock() << std::endl;

    // Restock the ingredients
    stock.restock();

    // Print the stock after restocking
    std::cout << "Stock after restocking: \n" << stock.getStock() << std::endl;

    if (stock.takeIngredients(ingredientsToTake)) {
        std::cout << "Ingredients taken successfully." << std::endl;
    } else {
        std::cout << "Not enough ingredients." << std::endl;
    }

    // Print the stock after taking ingredients
    std::cout << "Stock after taking ingredients: \n" << stock.getStock() << std::endl;

    return 0;
}