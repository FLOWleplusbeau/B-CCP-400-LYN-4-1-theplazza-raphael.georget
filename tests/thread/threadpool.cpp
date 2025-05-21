/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** threadpool
*/
#include "../../src/common/ThreadPool.hpp"
#include "../../src/Kitchens/IngredientStock.hpp"
#include <iostream>

#define nb_tasks 2
#define nb_threads 2
int main() {
    ThreadPool pool(nb_threads);
    IngredientStock stock;
    std::cout << "Initial stock: \n" << stock.getStock() << std::endl;
    for (int i = 0; i < nb_tasks; ++i) {
        pool.submit([i, &stock]() {
            std::cout << "Task " << i << " is running" << std::endl;
            while(!stock.takeIngredients({{DOUGH, 1}, {TOMATO, 1}, {GRUYERE, 1}})) {}
            std::this_thread::sleep_for(std::chrono::seconds(3));
        });
    }
    while (true) {
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        std::cout << "Nb tasks in progress: " << pool.getBusyCount() << std::endl;
        stock.restock();
    }
    return 0;
}