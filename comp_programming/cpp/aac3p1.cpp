// https://dmoj.ca/problem/aac3p1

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
    int a, b, c, d;
    cin >> a >> b >> c >> d;
    if (b > a && d > c) cout << "Go to the department store" << endl;
    else if (d > c) cout << "Go to the pharmacy" << endl;
    else if (b > a) cout << "Go to the grocery store" << endl;
    else cout << "Stay home" << endl;
    return 0;
}
// You need to just AC more