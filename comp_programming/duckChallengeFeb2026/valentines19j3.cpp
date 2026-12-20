// https://dmoj.ca/problem/valentines19j3
// booo long long
// end: 6:50pm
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
    string s;
    cin >> s;
    int l = 0, o = 0, v = 0, e = 0;
    for(char c: s) {
        if(c == 'l') l++;
        if(c == 'o') o += l;
        if(c == 'v') v += o;
        if(c == 'e') e += v;
    }
    cout << e << endl;

    return 0;
}
// You need to just AC more