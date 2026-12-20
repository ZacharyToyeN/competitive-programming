// https://open.kattis.com/problems/commercials
// it's longest contiguous subsequence 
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
const int MN = 1e5+5;
const int MOD = 1e9 + 7;
int arr[MN];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int n, p, a, t = 0, r = 1, l = 0; // total and run
    cin >> n >> p;
    cin >> t;
    if(t < 0) r = -1;
    for(int i = 0; i < n-1; i++) {
        cin >> a;
        arr[i] = a-p;
    }
    int s = 0, ans=0;
    for(int i = 0; i < n; i++) {
        s += arr[i]; // extend out the left side
        s = max(s, arr[i]); // chop off the left side if its negative
        ans = max(ans, s); // this must be optimal, because for any idx, i it gets the optimal left extension (by not including when it goes negative, and it will extend until it finds the best right idx)
    }
    cout << ans << endl;
    return 0;
}
// You need to just AC more