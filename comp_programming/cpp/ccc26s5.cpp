// https://dmoj.ca/problem/ccc26s5
// subtask one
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
    int t;
    cin >> t;
    for(int T = 0; T < t; T++) {
        int n, m, k, r, c;
        cin >> n >> m >> k >> r >> c; 
        int a = (n-2)*(m-2) - min(r-2, min(c-2, min(m-c-1, n-r-1)))-1; // 
        cout << r-2 << " " << c-2 << " " << m-c-1 << " " << n-r-1 << endl;
        cout << max(a, (ll)0) << endl;
    }

    return 0;
}
// You need to just AC more

/*
2
5 6 30 3 4
3 6 18 2 4

*/