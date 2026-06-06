#pragma once
#include "expense.h"
#include <string>
#include <vector>

class Category {
public:
    std::string _name;
    std::vector<Expense> _expenses;

    Category(std::string name);

    void addExpense(Expense expense);
    void printExpenses();
};