// https://dmoj.ca/problem/ccc26s1

#include <bits/stdc++.h>
#define ll long long
#define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MOVES[4][2] = {{0,1},{0,-1},{1,0},{-1,0}};
const int MN = 0;
const int MOD = 1e9 + 7;

int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int a, b, k, t;
    cin >> a >> b >> k >> t;
    int d = abs(b-a);
    int f = floor(d/k)+d%k;
    int s = floor(d/k)+1+(k-d%k);
    if(d%k==0) s=d+2;
    cout << min(f, s) << endl;
    
    // if(a==b && t==2) cout << 2 << endl;
    // else if(t == 1) cout << min(f, s) << endl;
    // else cout << max(f, s) << endl;

    return 0;
}
// You need to just AC more