// https://codeforces.com/contest/1829/problem/0
//brute force

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 0;

int main () {
    cin.sync_with_stdio(0); cin.tie(0);
    int t;
    string codeforces = "codeforces";
    string compare;
    cin >> t;
    for(int q = 0; q < t; q ++) {
        int total = 0;
        cin >> compare;
        for (int i = 0; i < 10; i++) if (compare[i] != codeforces[i]) total++;
        cout << total << endl;

    }
    return 0;
}

