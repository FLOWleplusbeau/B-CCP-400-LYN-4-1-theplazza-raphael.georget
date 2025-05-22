/*
** EPITECH PROJECT, 2025
** The Plaza
** File description:
** Test_reception
*/

#include <criterion/criterion.h>
#include <criterion/new/assert.h>
#include "../src/Reception/AReception.hpp"

class TestableReception : public Reception::AReception {
public:
    TestableReception(int m, int n, int t) : AReception(m, n, t) {}
    using AReception::parseSize;
    using AReception::parseType;
};

Test(ReceptionTests, ParseSize) {
    TestableReception reception(1, 2, 3);
    
    cr_assert_eq(reception.parseSize("S"), PizzaSize::S, "Failed parsing size S");
    cr_assert_eq(reception.parseSize("M"), PizzaSize::M, "Failed parsing size M");
    cr_assert_eq(reception.parseSize("L"), PizzaSize::L, "Failed parsing size L");
    cr_assert_eq(reception.parseSize("XL"), PizzaSize::XL, "Failed parsing size XL");
    cr_assert_eq(reception.parseSize("XXL"), PizzaSize::XXL, "Failed parsing size XXL");

    cr_assert_throw(reception.parseSize("XXXL"), std::invalid_argument, "Should throw for XXXL");
    cr_assert_throw(reception.parseSize("Small"), std::invalid_argument, "Should throw for Small");
    cr_assert_throw(reception.parseSize(""), std::invalid_argument, "Should throw for empty string");
}

Test(ReceptionTests, ParseType) {
    TestableReception reception(1, 2, 3);
    
    cr_assert_eq(reception.parseType("regina"), PizzaType::Regina);
    cr_assert_eq(reception.parseType("margarita"), PizzaType::Margarita);
    cr_assert_eq(reception.parseType("americana"), PizzaType::Americana);
    cr_assert_eq(reception.parseType("fantasia"), PizzaType::Fantasia);

    cr_assert_eq(reception.parseType("REGINA"), PizzaType::Regina);
    cr_assert_eq(reception.parseType("Margarita"), PizzaType::Margarita);

    cr_assert_throw(reception.parseType("pepperoni"), std::invalid_argument);
    cr_assert_throw(reception.parseType(""), std::invalid_argument);
}

Test(ReceptionTests, TakeCommand) {
    TestableReception reception(1, 2, 3);

    cr_assert_none_throw(reception.takeCommand("regina XL x2"));
    cr_assert_none_throw(reception.takeCommand("margarita S x1; americana M x3"));

    cr_assert_throw(reception.takeCommand("regina XL"), std::invalid_argument);
    cr_assert_throw(reception.takeCommand("pepperoni L x1"), std::invalid_argument);
    cr_assert_throw(reception.takeCommand("regina XXXL x1"), std::invalid_argument);
    cr_assert_throw(reception.takeCommand("regina XL 2"), std::invalid_argument);
}

Test(ReceptionTests, GetLastCommand) {
    TestableReception reception(1, 2, 3);
    
    reception.takeCommand("regina XL x2");
    pizza_t lastCommand = reception.getLastCommand();
    
    cr_assert_eq(lastCommand.type, PizzaType::Regina);
    cr_assert_eq(lastCommand.size, PizzaSize::XL);
    cr_assert_eq(lastCommand.quantity, 2);
    
    reception.takeCommand("margarita S x3");
    lastCommand = reception.getLastCommand();
    
    cr_assert_eq(lastCommand.type, PizzaType::Margarita);
    cr_assert_eq(lastCommand.size, PizzaSize::S);
    cr_assert_eq(lastCommand.quantity, 3);
}
