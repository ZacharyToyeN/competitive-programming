// g++ FILE NAME
// ./a.out
#include <iostream> // cout << and cin <<
#include <vector> // ?
using namespace std; // Don't have to use std:: every time

int main () {
    vector<int> numbers = {1, 2, 3, 4, 5}; // wierd brackets but ok
    cout << "numbers = ";

    // ranged loop
    for (const int& i : numbers) {
        cout << i << "  ";
    }
    cout << '\n';
    return 0;
}

// C++ for strings
// Contrustors and destructors (kinda garabage collection-ish)
// The c++ programming language book by creator of c++ lang

