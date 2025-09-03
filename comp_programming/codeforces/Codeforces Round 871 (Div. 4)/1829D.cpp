// https://codeforces.com/contest/1829/problem/D

//brute force
#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 1e7;
queue<int> qu;

int main () {
    cin.sync_with_stdio(0); cin.tie(0);
    int t;
    cin >> t;
    for (int q = 0; q < t; q++ ) {
        while(!qu.empty()) qu.pop(); // clean queue
        int n, m; // from n target of m
        bool switchblade = false;
        cin >> n >> m; // always into 1/3 and 2/3s brute force?
        // if (m > n) { // edge case of where target greater than number
        //     cout << "NO" << endl;
        //     continue;
        // }
        qu.push(n);
        while(! qu.empty()) {
            int num = qu.front();
            qu.pop();
            if (num < m) continue;
            if (num == m) {
                switchblade = true;
                break;
            }
            if (num % 3 == 0) {
                qu.push((num / 3) * 2);
                qu.push(num / 3);
            }
        }
        if(switchblade) cout << "YES" << endl;
        else cout << "NO" << endl;
    }

    return 0;
}

