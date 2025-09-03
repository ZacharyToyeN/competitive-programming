// https://codeforces.com/contest/1829/problem/B

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 0;

int main () {
    cin.sync_with_stdio(0); cin.tie(0);
    int t, temp;
    cin >> t;
    for(int q = 0; q < t; q++) {
        int n;
        cin >> n;
        int total = 0, max = 0;
        for(int i = 0; i < n; i++) {
            cin >> temp;
            if (temp == 0) total++;
            else total = 0;
            if (total > max) max = total;
        }
        cout << max << endl;
    }

    return 0;
}

