// https://dmoj.ca/problem/wc16fs1

// If E <= B, then its N*E
// sort by Mi, then if num installed < mods[l]. inc l and add mods[l] else, dec r and add E.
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
const int MN = 2e5 + 5;
const int MOD = 1e9 + 7;

int mods[MN];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, E, B;
    cin >> N >> E >> B;
    for(int i = 0; i < N; i+=) cin >> mods[i];
    sort(mods, mods + N);
    int l = 0, r = 0; // 2 pointer? Is that what this is called or nah?

    return 0;
}
// You need to just AC more