// https://dmoj.ca/problem/wc16fj1

// Can't read pt. 2
// Huh?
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
const int MN = 103;
const int MOD = 1e9 + 7;

int wins[MN];
int pts[MN][MN];
int N;

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    cin >> N;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            cin >> pts[i][j];
        }
    }

    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            if(pts[i][j] > pts[j][i]) wins[i]++;
        }
    }

    int b = 0, w = 0;
    for(int i = 0; i < N; i++) {
        if(wins[i] > w) {
            b = i;
            w = wins[i];
        }
    }
    cout << b+1 << endl;

    return 0;
}
// You need to just AC more
