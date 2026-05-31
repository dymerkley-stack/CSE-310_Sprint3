#include "Category.h"
#include <iostream>

Category::Category(std::string name) {
    this->name = name;
}

void Category::addExpense(float expense) {
    expenses.push_back(expense);
}

void Category::printExpenses() {
    for (float expense : expenses) {
        std::cout << expense << '\n';
    }
}