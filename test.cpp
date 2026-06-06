#include <iostream>
#include <thread>
#include <chrono>
#include <random>

using namespace std;

int main() {
    cout << "Hello World!\n";

    //print and read
    cout << "Please give an int";
    int x;
    cin >> x;
    cout << "Your number is " << x;

    //if and else if statements
    if (x>=5){
        //do stuff here
    }
    else if (x == 4){
        //do other stuff
    }
    else{
        //do default stuff
    }

    //while loops
    int i = 0;
    while (i < 5){
        i++;
    }

    do{
        //stuff you want to run at least once
        x/=2;
    } while (x>100);

    //switch statements
    switch (x){
        case 1:
        cout << "Monday";
        break;
        case 2:
        cout << "Tuesday";
        break;
        case 3:
        cout << "Wednesday";
        break;
        case 4:
        cout << "Thursday";
        break;
        case 5:
        cout << "Friday";
        break;
        case 6:
        cout << "Saturday";
        break;
        default:
        cout << "Sunday";
        break;
    }

    //for loop
    int myNumbers[5] = {10, 20, 30, 40, 50};
    for (int num : myNumbers) {
      cout << num << "\n";
    }


    //time feature
    std::this_thread::sleep_for(std::chrono::seconds(3));
    std::this_thread::sleep_for(std::chrono::milliseconds(500));

    //measuring time
    auto start = std::chrono::steady_clock::now();
    //Stuff here
    auto end = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    //random
    std::random_device rd;      // seed source
    std::mt19937 gen(rd());     // random number generator

    std::uniform_int_distribution<> dist(1, 100);

    int num = dist(gen);


    //50 50
    std::bernoulli_distribution coin(0.5);

    if (coin(gen))
        std::cout << "Heads\n";
    else{
        std::cout << "Tails\n";}



    
    









    return 0;
}
