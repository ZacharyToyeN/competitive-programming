// https://dmoj.ca/problem/dmopc14c6p3
// Can't read

// float and doubles are bad . . . or something
// loops shouldn't tle because of lower constraints
#include <bits/stdc++.h>
#define ll long long
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 1e5 + 1;
const int max_cap = 251;
const int old_cap = 132;
int s, n, p, cars = 1, people = 0, old_cars = 1;

int main () {
    cin.sync_with_stdio(0); cin.tie(0);
    cin >> s;
    for (int i = 0; i < s; i++) {
        cin >> n >> p;
        people = floor((float)people * ((100 - (float)p) / 100));
        cout << people<<endl;
        people += n;
        while (people > cars * max_cap) cars++; // set new number of cars
        while (people > old_cars * old_cap) old_cars++;
    }
    cout << people << endl;
    cout << old_cars - cars << "\n";

    return 0;
}
// You need to just AC more (this is now free motivation)
/*
3
234 100
100 0
100 25


*/