// https://dmoj.ca/problem/ccc08s3

// probably has to be bfs
// lower time using bool array?
// break early if found?

// ok it's now fast enough but now 1 case wrong
// change order of vis?

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 20 + 3;
const pair<int, int> MOVES[4] = {{0,1},{0,-1},{1,0},{-1,0}};

int graph[MN][MN];
bool vis[MN][MN];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int t;
    cin >> t;
    for (int z = 0; z < t; z++) {
        for (int i = 0; i < MN; i++) {
            for (int j = 0; j < MN; j++) {
            vis[i][j] = false;
            graph[i][j] = 0;
            }
        }
        int r, c;
        char temp;
        cin >> r >> c;
        for (int i = 0; i < r; i++) {
            for (int j = 0; j < c; j++) {
                cin >> temp;
                if (temp == '+') graph[i][j] = 1;
                else if (temp == '|') graph[i][j] = 2;
                else if (temp == '-') graph[i][j] = 3;
                // '*' is left as 0
            }
        }
        queue<pair<int, int>> qu;
        while(!qu.empty()) qu.pop();
        qu.push(mp(1, 0)); // vis, (r+20)*rows + c for second / (r+20) = r and second % (r+20) = c
        bool breaker = false; // not really an optimization, just perhaps a tiny bit better
        while (!qu.empty()) {
            int dist = qu.front().first;
            int x = qu.front().second / (r+100);
            int y = qu.front().second % (r+100);
            qu.pop();
            if (vis[x][y] == true) continue;
            vis[x][y] = true;
            if (x == r-1 && y == c-1) {
                cout << dist << endl;
                breaker = true;
                break;
            }
            // cout << "X "  << x << " y " << y << " dist " << dist << endl;
            for (auto move: MOVES) {
                if (graph[x][y] == 3 && move.second == 0) continue; // same but  left right
                if (graph[x][y] == 2 && move.first == 0) continue; // if not moving up/down and its up down skip
                int nextx = move.first + x;
                int nexty = move.second + y;
                if (nexty < 0 || nextx < 0 || nextx >= r || nexty >= c) continue; // out of range
                if (vis[nextx][nexty] || graph[nextx][nexty] == 0) continue; // already lower amount of moves
                // cout << "Next " << nextx << " " << nexty << endl;
                qu.push(mp((dist + 1), nextx * (r + 100) + nexty));
            }
        //     cout << "X " << x << " Y " << y << endl;
        //     for (int i =0;i<r;i++) {
        //     for(int j=0;j<c;j++) {
        //         cout << vis[i][j] << " ";
        //     }
        //     cout << endl;
        // }
            if (breaker) break;
        }
        if(!breaker) cout << "-1" << endl;

    }
    return 0;
}
// You need to just AC more (this is now free motivation)
/*
1
5
5
----+
+++++
+****
-|-|*
|+|-+

*/