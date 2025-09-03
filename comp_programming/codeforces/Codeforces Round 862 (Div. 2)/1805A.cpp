// https://codeforces.com/contest/1805/problem/A

// XOR

#include <bits/stdc++.h>
#define ll long long
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = (2 << 8) + 1;

int n, t, tot, temp;
int main () {
    cin.sync_with_stdio(0); cin.tie(0);
    cin >> t;
    for (int z = 0 ; z < t; z++) {
        cin >> n;
        cin >> temp;
        tot = temp;
        for (int i = 1; i < n; i++){
            cin >> temp;
            tot ^= temp; // xor the total by temp
        }
        if(tot == 0) cout << "0\n";
        else if (n % 2 == 0) { // even so the XOR is useless
            cout << "-1\n";
        }
        else { // odd
            cout << tot << "\n"; // output the opposite of the number because odd xors turn into 1 xor
        }
    }
    return 0;
}