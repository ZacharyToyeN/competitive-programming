// https://dmoj.ca/problem/uacc1p1

#include <bits/stdc++.h>

using namespace std;


int main() {
    int N;
    cin >> N;
    if(N % 45 != 0) {
        cout << "Rip Bob!" << endl;
        return 0;
    }
    if(((N - 45) / 45) % 2 == 0) {
        cout << "Let's go Bob!" << endl;
    }
    else {
        cout << "Rip Bob!" << endl;
    }


    return 0;
}