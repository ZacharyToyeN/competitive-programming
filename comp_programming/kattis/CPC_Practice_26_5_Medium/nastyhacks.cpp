// https://open.kattis.com/contests/cxybgo/problems/nastyhacks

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
    int n;
    cin >> n;
    for(int z = 0; z < n; z++) {
        int a, b, c;
        cin >> a >> b >> c;
        if(a == b-c) cout << "does not matter" << endl;
        else if(a < b-c) cout << "advertise" << endl;
        else cout << "do not advertise" << endl;
    }

    return 0;
}
// You need to just AC more