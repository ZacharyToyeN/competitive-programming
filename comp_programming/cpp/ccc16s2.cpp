// https://dmoj.ca/problem/ccc16s2

// Exams over!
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
const int MN = 100+3;
const int MOD = 1e9 + 7;

int d[MN], p[MN];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int T, N;
    cin >> T >> N;
    for(int i = 0; i < N; i++) cin >> d[i];
    for(int i = 0; i < N; i++) cin >> p[i];
    sort(d, d+N);
    sort(p, p+N);
    int ans = 0;
    if(T == 1) {
        for(int i = 0; i < N; i++) ans += max(d[i], p[i]);
    }
    else {
        for(int i = 0; i < N; i++) ans += max(d[i], p[N-1-i]);
    }
    cout << ans << endl;
    return 0;
}
// You need to just AC more