#include <iostream>
using namespace std;
#include <thread>
#include <chrono>
#include <vector>
#include "Category.h"
#include "Expense.h"
#include <limits>
#include <fstream>

int main(){
    bool quit = false;
    int response;

    vector<Category> categories;
    vector<Expense> incomes;

    cout << "Welcome to the Super Expense Tracker Plus Deluxe\n";
    cout << "Please enter your credit card information to continue\n";
    std::this_thread::sleep_for(std::chrono::seconds(3));
    cout << "Just kidding I guess\n";

    do{//this is the menu where you can select what to do
        cout << "Menu:\n";
        cout << "1. Add an income\n";
        cout << "2. Add an expense\n";
        cout << "3. Add an expense category\n";
        cout << "4. Show all incomes and expenses\n";
        cout << "5. Save file\n";
        cout << "6. Load file\n";
        cout << "7. Delete an income\n";
        cout << "8. Delete an expense\n";
        cout << "9. Delete an expense category\n";
        cout << "0. Quit\n";

        //switch to go throught the different possible responses
        cin >> response;
        switch(response){
            case 1:{
                cout << "Please enter a name for the income.\n";
                std:: string name;
                getline(cin >> ws, name);
                cout << "Please enter the value.\n";
                float price;
                cin >> price;
                Expense temp(name, price);
                incomes.push_back(temp);
            break;}
            case 2:{
                //this section displays the categories to select
                int cat = 1;
                if (categories.size() == 0){
                    cout << "Please enter an expense category first.\n";
                    std::string name;
                    getline(cin >> ws, name);
                    Category temp(name);
                    categories.push_back(temp);
                }
                else{
                    cout << "Please select an expense category.\n";
                    int i = 1;
                    for (Category c : categories){
                        cout << i << ". " << c._name << "\n";
                        i++;
                    }

                    cin >> cat;
                }
                //user enters the expense
                cout << "Please enter a name for the expense.\n";
                std:: string name;
                getline(cin >> ws, name);
                cout << "Please enter the cost.\n";
                float price;
                cin >> price;
                Expense temp(name, price);
                categories[cat-1].addExpense(temp);
            
            break;}
            case 3:{
                //this section gets the name of a category, contructs it then
                cout << "Please enter a name for the expense category.\n";
                std::string name;
                getline(cin >> ws, name);
                Category temp(name);
                categories.push_back(temp);
            break;}
            case 4:{
                float totalIncome = 0;
                float totalExpense = 0;
                cout << "Incomes: \n";//prints all incomes
                for (Expense income : incomes){
                    totalIncome += income._cost;
                    cout << income._name << ": " << income._cost << "\n";
                }
                cout << "\n";
                for (Category c : categories){//prints all categories and expenses
                    int i =1;
                    cout <<  "Category: " + c._name + "\n";
                    for (Expense e : c._expenses){
                        totalExpense += e._cost;
                        cout << i << ": " << e._name << ": " << e._cost << "\n";
                        i++;
                    }
                }//calculates if living above or below means
                cout << "Left Over or Debt\n";
                float difference = totalIncome - totalExpense;
                cout << difference << "\n\n";

                cout << "Press Enter to continue...";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cin.get();
            break;}
            case 5:{
                ofstream file("expenses.txt");
                //saves the income data
                for (Expense& i : incomes){
                    file << "INCOME|" << i._name << "|" << i._cost << "\n";
                }
                //cycles through all of the expense categories and lists all of the expenses
                for (Category& c : categories) {
                    file << "CATEGORY|" << c._name << "\n";
                
                    for (Expense& e : c._expenses) {
                        file << "EXPENSE|" << e._name << "|" << e._cost << "\n";
                    }
                }
            break;}
            case 6:{
                incomes.clear();
                categories.clear();
                ifstream file("expenses.txt");
                string line;
                Category* currentCategory = nullptr;
                //while loop cycles through all lines of text file
                while (getline(file, line)){
                    //finds those labeled income
                    if (line.substr(0,7) == "INCOME|"){
                        string rest = line.substr(7);
                        size_t pos = rest.find("|");
                        string incomeName = rest.substr(0, pos);
                        float value = stof(rest.substr(pos + 1));
                        incomes.emplace_back(incomeName, value);
                    }//finds those labeled expense
                    else if (line.substr(0,9) == "CATEGORY|"){
                        string catName = line.substr(9);
                        categories.emplace_back(catName);
                        currentCategory = &categories.back();
                    }//finds those labeled 
                    else if (line.substr(0, 8) == "EXPENSE|") {

                        string rest = line.substr(8);

                        size_t pos = rest.find('|');

                        string expenseName = rest.substr(0, pos);

                        float cost = stof(rest.substr(pos + 1));

                        currentCategory->addExpense(
                            Expense(expenseName, cost)
                        );
                    }
                }
            break;}
            case 7:{
                cout << "Select an income to delete\n";
                int j = 1;
                for (Expense i : incomes){
                    cout << j << ". " << i._name << "\n";
                    j++;
                }
                int index;
                cin >> index;
                if (index >= 1 && index <= incomes.size())
                {
                    incomes.erase(incomes.begin() + index - 1);
                }
            break;}
            case 8:{
                cout << "Select an expense to delete\n";
                int j = 1;
                vector<pair<int,int>> pairs;
                for (Category i : categories){
                    cout << "Category: " << i._name << "\n";
                    int start = j;
                    for (Expense e : i._expenses){
                        cout << j << ". " << i._name << ": " << e._cost << "\n";
                        j++;
                    }
                    int end = j -1;
                    if (!i._expenses.empty())
                    {
                        pairs.push_back({start, end});
                    }
                    
                }
                int index;
                cin >> index;
                for (int p = 0; p < pairs.size(); p++){
                    //finds the category that contains the index range
                    if (index >= pairs[p].first && index <= pairs[p].second){
                        Category& tempCat = categories[p];
                        //this line gets the category, then vector of expenses, then eliminates the selected expense from the vector
                        //all expenses are listed with a number, the index minus the start of the category gives the index of the expense to be deleted
                        tempCat._expenses.erase(
                        tempCat._expenses.begin()
                        + (index - pairs[p].first)
                    );
                    break;
                    }
                }
            break;}
            case 9:{
                cout << "Warning Deleting a category will also delete all associated expenses.\n";
                std::this_thread::sleep_for(std::chrono::seconds(2));

                cout << "Select an expense category to delete\n";
                int j = 1;
                for (Category i : categories){
                    cout << j << ". " << i._name << "\n";
                    j++;
                }
                int index;
                cin >> index;
                categories.erase(categories.begin() + (index-1));
            break;}
            case 0:
            quit = true;
            break;
        }
    }while (!quit);

    
    return 0;
}