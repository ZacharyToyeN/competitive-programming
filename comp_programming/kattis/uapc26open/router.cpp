// https://uapc26.kattis.com/contests/uapc26open/problems/router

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
    int N, mx=0, lx=0, my=0, ly=0, x=0,y=0;
    cin >> N;
    for(int t = 0; t <N; t++) {
        char a; int b;
        cin >> a >> b;
        if(a == 'U') x += b;
        if(a == 'D') x -= b;
        if(a == 'L') y += b;
        if(a == 'R') y -= b;
        mx = max(mx, x);
        lx = min(lx, x);
        ly = min(ly, y);
        my = max(my, y);
    }
    cout << (40+my-ly) <<  " " << (40+ mx-lx) << endl;

    return 0;
}
// You need to just AC more