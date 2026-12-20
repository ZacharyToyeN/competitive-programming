// https://codeforces.com/contest/2183/problem/C
// I'm just lazy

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
        int n, m, k;
        cin >> n >> m >> k;
        int g = max(abs(k-n), k - 1);
        int l = n - g - 1;
        int ans = 1;
        for(int i = 1; i <= g; i++) {
            int gk = 2*i-1;
            if(gk > m) break;
            ans = max(ans,i+1+min(l,m-gk));
        }
        cout << ans << endl;
    }

    return 0;
}
// You need to just AC more