// https://codeforces.com/contest/1829/problem/C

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
    cin >> t;
    for (int q = 0; q < t;q++) {
        int n, b1 = INF, b2 = INF, mixed = INF;
        int time, skills;
        cin >> n;
        for (int i = 0; i < n; i++) {
            cin >> time >> skills;
            if (skills == 01) { // check against s1
                if(time < b1) b1 = time;
            }
            if (skills == 10) { // check against s1
                if(time < b2) b2 = time;
            }
            if(skills == 11) {
                if (time < mixed) mixed = time;
            }
        }
        if (min((b1 + b2), mixed) == INF) cout << "-1" << endl;
        else cout << min((b1 + b2), mixed) << endl;
    }
    return 0;
}

