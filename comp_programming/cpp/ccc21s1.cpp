// https://dmoj.ca/problem/ccc21s1

// just math

#include <bits/stdc++.h>
using namespace std;

const int MN = 1e4;
double sides[MN], bot[MN];


int main() {
    int N;
    cin >> N;
    for(int i = 0; i < N+1;i++) cin >> sides[i];
    for(int i = 0;i < N; i++) cin >> bot[i];
    double tot = 0;
    for(int i = 0; i < N; i++) {
        tot += (sides[i]+sides[i+1])/2 *bot[i];
    }
    cout << fixed << tot << endl;

    return 0;
}