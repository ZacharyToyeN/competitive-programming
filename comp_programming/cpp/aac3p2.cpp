// https://dmoj.ca/problem/aac3p2
// This shouldn't be 5p
#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MOVES[4][2] = {{0,1},{0,-1},{1,0},{-1,0}};
const int MN = 0;
const int MOD = 1e9 + 7;

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int k, d, n, s = 10, z = 1;
    cin >> k >> d;
    for (int i = 0; i < d; i++) {
        cin >> n;
        if(n && n < s) s = n;
        if(!n) z = 0;
    }
    if(s == 10) cout << -1 << endl;
    else {
        cout << s;
        for(int i = 0; i < k-2; i++) {
            if(z) cout << s;
            else cout << 0;
        }
        if(k >= 2) cout << s;
        cout << endl;
    }
    return 0;
}
// You need to just AC more
