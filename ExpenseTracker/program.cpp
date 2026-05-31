#include <iostream>
using namespace std;
#include <thread>
#include <chrono>
#include <vector>
#include "Category.h"
#include "Expense.h"

int main(){
    bool quit = false;
    int response;

    vector<float> incomes;
    vector<Category> categories;

    cout << "Welcome to the Super Expense Tracker Plus Deluxe\n";
    cout << "Please enter your credit card information to continue\n";
    std::this_thread::sleep_for(std::chrono::seconds(3));
    cout << "Just kidding I guess\n";

    do{//this is the menu where you can select what to do
        cout << "Menu:\n";
        cout << "1. Add income";
        cout << "2. Add expense";
        cout << "3. Add category";
        cout << "4. Save file";
        cout << "5. Load file";
        cout << "0. Quit";

        //switch to go throught the different possible responses
        cin >> response;
        switch(response){
            case 1:
            //add income
            break;
            case 2:
            //add expense
            break;
            case 3:{
            //this section gets the name of a category, contructs it then
            cout << "Please enter a name for the category";
            std::string name;
            cin >> name;
            Category temp(name);
            categories.push_back(temp);
            break;}
            case 4:
            //add a way to save 
            break;
            case 5:
            //add a way to load files
            break;
            case 0:
            quit = true;
            break;
        }
    }while (!quit);

    ;
    return 0;
}