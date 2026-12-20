// https://dmoj.ca/problem/valentines18j2
// Solve: 
// too lazy for bin search smh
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
    int n, x, y, ans=0;
    cin >> n >> x >> y;
    float a = -y/2, b=y/2+x, c=n;
    int ans2 = (-b - sqrt((pow(b, 2))-4*a*c))/2*a;
    int ans3 = (-b + sqrt((pow(b, 2))-4*a*c))/2*a;
    cout << ans2 << " " << ans3 << endl;

    // int s = 0;
    // while(n > 2*s) {
    //     s += x;
    //     x -= y;
    //     ans += 1;
    //     if(n < 2*s) break;
    //     if(x <= 0) {
    //         ans = -1;
    //         break;
    //     }
    // }
    // if(ans == -1) cout << "RIP\n";
    // else cout << ans << "\n";

    return 0;
}
// You need to just AC more

// 100 -3
// 100 + 97 + 94
