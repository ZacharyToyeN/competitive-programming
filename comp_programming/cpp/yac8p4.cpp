// https://dmoj.ca/problem/yac8p4
// sub 1
// josh win

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 100 +3;

int board[MN][2];
int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, M, T, lastx, lasty;
    int mx = 1, my = 1;
    cin >> N >> M >> T;
    for(int i = 0; i < T; i++) {
        cout << 2 << endl << flush; // play defensive
        while(true) {
            int row, col;
            cin >> row >> col;
            cin >> lastx >> lasty;
            if(mx != row && col != my) {
                cout << mx << " " << my << endl << flush;
            } else { // only base case
                if(my + 1 > M) cout << mx << " " << my - 1 << endl << flush;
                else cout << mx << " " << my + 1 << endl << flush;
            }
            mx = lastx;
            my = lasty;
            lastx = row;
            lasty = col;
            char c;
            cin >> c;
            if(c == 'W') break;
            if(c == 'L' || c == 'I') return 0;
            if(c == 'C') continue;
        }
    }
    return 0;
}
// You need to just AC more (this is now free motivation)