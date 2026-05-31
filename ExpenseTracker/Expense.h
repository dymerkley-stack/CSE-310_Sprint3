#pragma once
#include <string>

class Expense {
public:
    std::string _name;
    float _cost;

    Expense(std::string name, float cost);
};