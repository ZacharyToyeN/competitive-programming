// https://codeforces.com/contest/1797/problem/0
// Max of 4, check for edges cases
// This is because you can just surround 1 tile with 4 others to block it
// Find edges cases where it's not the case

#include <bits/stdc++.h>
#define ll long long
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 1e9; // not needed
const pair<int, int> MOVES[4] = {    {0, 1},
                             {-1, 0},       {1, 0},
                                     {0, -1},
};

int main () {
    cin.sync_with_stdio(0); cin.tie(0);
    int x1, y1, x2, y2, n, m, t;
    cin >> t;
    for (int _ = 0; _ < t; _++) {
        cin >> n >> m;
        cin >> x1 >> y1 >> x2 >> y2;
        int reqTiles = 4;
        int rqTemp = 4;
        for (pair<int, int> pos_move: MOVES) {
            int dx = pos_move.first;
            int dy = pos_move.second;

            int xx = dx + x1;
            int yy = dy + y1;
            if(xx <= 0 || xx > n || yy <= 0 || yy > m) {
                rqTemp--;
            }
        }
        reqTiles = min(rqTemp, reqTiles);
        // cout << "X max tiles " << rqTemp << endl;

        rqTemp = 4;
        for (pair<int, int> pos_move: MOVES) {
            int dx = pos_move.first;
            int dy = pos_move.second;

            int xx = dx + x2;
            int yy = dy + y2;
            if(xx <= 0 || xx > n || yy <= 0 || yy > m) {
                rqTemp--;
            }
        }
        reqTiles = min(rqTemp, reqTiles);
        // cout << "Y max tiles " << rqTemp << endl;

        cout << reqTiles << "\n";
    }

    return 0;
}

