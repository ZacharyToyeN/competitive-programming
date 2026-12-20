// https://codeforces.com/problemset/problem/2275/A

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
    int T;
    cin >> T;
    for(int t = 0; t < T; t++) {
        int r, x, y;
        cin >> r >> x >> y;
        cout << x + r << " " << y << endl;
    }

    return 0;
}
// You need to just AC more