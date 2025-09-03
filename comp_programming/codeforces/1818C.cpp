// https://codeforces.com/contest/1818/problem/C

// create a prefix array?
// Then make a segtree . .. . AHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH
// for O(LogN) queries

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 2e5 + 5;
const int MST = 2 << 18;

int prefix[MN];
int sequence[MN];
int segtree[MST]; // index starting at 1

int main () {
    cin.sync_with_stdio(0); cin.tie(0);
    int n, q;
    cin >> n >> q; // n = len array, q = queries

    int decrease = 1;
    cin >> sequence[1];
    prefix[1] = 1;
    for (int i = 2; i < n + 1; i++ ) {
        cin >> sequence[i];
        if (sequence[i] <= sequence[i-1]) {
            decrease += 1;
            if (decrease == 3){
                decrease
            }
        }
        else()

    }

    return 0;
}

