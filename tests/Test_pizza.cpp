/*
** EPITECH PROJECT, 2025
** plazza
** File description:
** Test_pizza.cpp
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include "../src/common/Pizza.hpp"

Test(Pizza, test_constructor)
{
    Pizza pizza(Regina, M);
    cr_assert_eq(pizza.type, Regina);
    cr_assert_eq(pizza.size, M);
}

Test(Pizza, test_pack_unpack)
{
    Pizza original(Regina, M);
    uint8_t packed = original.pack();
    Pizza unpacked = Pizza::unpack(packed);

    cr_assert_eq(unpacked.type, original.type);
    cr_assert_eq(unpacked.size, original.size);
}

//Test(Pizza, test_pack_unpack_all_combinations)
//{
//    PizzaType types[] = {Regina, Margarita, Americana, Fantasia};
//    PizzaSize sizes[] = {S, M, L, XL, XXL};
//
//    for (auto type : types) {
//        for (auto size : sizes) {
//            Pizza original(type, size);
//            uint8_t packed = original.pack();
//            Pizza unpacked = Pizza::unpack(packed);
//
//            cr_assert_eq(unpacked.type, original.type);
//            cr_assert_eq(unpacked.size, original.size);
//        }
//    }
//}

Test(Pizza, test_baking_time)
{
    cr_assert_eq(Pizza(Margarita, M).getBaseBakingTime(), 1);
    cr_assert_eq(Pizza(Regina, M).getBaseBakingTime(), 2);
    cr_assert_eq(Pizza(Americana, M).getBaseBakingTime(), 2);
    cr_assert_eq(Pizza(Fantasia, M).getBaseBakingTime(), 4);
}

Test(Pizza, test_ingredients_margarita)
{
    Pizza pizza(Margarita, M);
    std::vector<std::string> ingredients = pizza.getIngredients();
    std::vector<std::string> expected = {"dough", "tomato", "gruyere"};

    cr_assert_eq(ingredients.size(), expected.size());
    for (size_t i = 0; i < ingredients.size(); ++i) {
        cr_assert_str_eq(ingredients[i].c_str(), expected[i].c_str());
    }
}

Test(Pizza, test_ingredients_regina)
{
    Pizza pizza(Regina, M);
    std::vector<std::string> ingredients = pizza.getIngredients();
    std::vector<std::string> expected = {"dough", "tomato", "gruyere", "ham", "mushrooms"};

    cr_assert_eq(ingredients.size(), expected.size());
    for (size_t i = 0; i < ingredients.size(); ++i) {
        cr_assert_str_eq(ingredients[i].c_str(), expected[i].c_str());
    }
}

Test(Pizza, test_ingredients_americana)
{
    Pizza pizza(Americana, M);
    std::vector<std::string> ingredients = pizza.getIngredients();
    std::vector<std::string> expected = {"dough", "tomato", "gruyere", "steak"};

    cr_assert_eq(ingredients.size(), expected.size());
    for (size_t i = 0; i < ingredients.size(); ++i) {
        cr_assert_str_eq(ingredients[i].c_str(), expected[i].c_str());
    }
}

Test(Pizza, test_ingredients_fantasia)
{
    Pizza pizza(Fantasia, M);
    std::vector<std::string> ingredients = pizza.getIngredients();
    std::vector<std::string> expected = {"dough", "tomato", "eggplant", "goat cheese", "chief love"};

    cr_assert_eq(ingredients.size(), expected.size());
    for (size_t i = 0; i < ingredients.size(); ++i) {
        cr_assert_str_eq(ingredients[i].c_str(), expected[i].c_str());
    }
}
