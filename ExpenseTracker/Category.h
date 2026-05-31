#pragma once
#include <string>
#include <vector>

class Category {
public:
    std::string name;
    std::vector<float> expenses;

    Category(std::string name);

    void addExpense(float expense);
    void printExpenses();
};