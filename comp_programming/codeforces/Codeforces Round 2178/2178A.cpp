// https://codeforces.com/contest/2178/problem/A
// see if there is more than 1 Y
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
    int N;
    cin >> N;
    for(int n = 0; n < N; n++) {
        string s;
        cin >> s;
        int y = 0;
        for(char i: s) {
            if(i == 'Y') y++;
        }
        if(y >= 2) cout << "NO" << endl;
        else cout << "YES" << endl;
    }


    return 0;
}
// You need to just AC more