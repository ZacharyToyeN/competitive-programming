// https://dmoj.ca/problem/ccc17j2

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

int bitwiseAdd(int a, int b) {
    if (!b) return a;
    return bitwiseAdd((a ^ b), (a & b) << 1);
}

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int n, k, t=0;
    cin >> n >> k;
    for(int i = 0; i <= k; i++) {
        t = bitwiseAdd(t, n); // This is so annoying to do
        
        n = bitwiseAdd((n << 3), (n << 1)); // 8n + 2n
    }
    cout << t << endl;

    return 0;
}
// You need to just AC more
