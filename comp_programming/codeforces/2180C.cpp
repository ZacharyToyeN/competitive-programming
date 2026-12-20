// https://codeforces.com/problemset/problem/2180/C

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
const int MN = 1e9+3;
const int MOD = 1e9 + 7;

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int t, n, k;
    cin >> t;
    for(int T = 0; T < t; T++) {
        cin >> n >> k;
        if (k%2==1) {
            for(int i = 0; i < k; i++) {
                cout << n;
                if(i!=k-1) cout << " ";
            }
            cout << endl;
        }
        else {
            for(int i =0; i <k-1; i++) cout << n << " ";
            cout << "0" << endl;
        }
    }

    return 0;
}
// You need to just AC more