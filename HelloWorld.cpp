#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>

using namespace std;

int main() {
    //C++ is a statically typed language. You have to give the type of the variable on creation
    //Python is a dynamically typed language

    /*
    * Int, 4 bytes, -2B to +2B
    * short, 2 bytes, -32000 to 32000
    * long - same as int
    * long long 8 bytes
    * double floating point - 8 bytes
    * Also have float, double long double in increasing amount of memmory (4, 8, 8)
    * bool
    * char - single characters
    */

    double price = 99.99;
    float interestRate = 3.67f;

    long fileSize = 90000L;

    char letter = 'a';

    bool isValiid = false;

    //auto is also used to let the compiler decide the type

    int number = 0b11111111;
    int hexNumber = 0xFF;


    //Narrowing - storing a larger number in a smaller memmory space like below

    int million = 1'000'000;
    short another = million;

    //cout << another;
    long elapsedSeconds = time(nullptr);
    srand(elapsedSeconds);
    //Use mod 10 to get random between 0 to 9
    int random = rand() % 10;
    cout << random;


    return 0;
}