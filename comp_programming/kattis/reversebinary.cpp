// https://open.kattis.com/problems/reversebinary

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
    int p = 30;
    while(pow(2,p) > n) p--;
    int ans = 0, rp = 0;
    while(p >= 0) {
        if(pow(2,p) <= n) {
            n -= pow(2,p);
            ans += pow(2,rp);
        }
        else {
        }
        p--;
        rp++;
    }
    cout << ans << endl;

    return 0;
}
// You need to just AC more