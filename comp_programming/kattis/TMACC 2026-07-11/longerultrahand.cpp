// https://open.kattis.com/contests/noxcem/problems/longerultrahand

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
const int MN = 1e6+5;
const int MOD = 1e9 + 7;

int arr[MN];

int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int n, x, y, s=0, m=0;
    cin >> n >> x >> y;
    for(int i = 0; i < n; i++) {
        cin >> arr[i];
        s+=arr[i];
        m=max(m,arr[i]);
    }
    long double d = x*x+y*y;
    if(min((ll)0,2*m-s)*(2*m-s)<=d && s*s>=d && n>1 || (n==1&&s*s==d)) cout << "Yes" << endl;
    else cout << "No" << endl;

    return 0;
}
// You need to just AC more