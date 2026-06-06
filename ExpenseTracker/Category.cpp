#include "Category.h"
#include <iostream>

Category::Category(std::string name) {
    this->_name = name;
}

void Category::addExpense(Expense expense) {
    _expenses.push_back(expense);
}

void Category::printExpenses() {
    for (Expense expense : _expenses) {
        std::cout << expense._name + ": " << expense._cost << '\n';
    }
}