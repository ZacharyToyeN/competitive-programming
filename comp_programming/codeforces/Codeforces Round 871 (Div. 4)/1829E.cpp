// https://codeforces.com/contest/1829/problem/E
// simple bfs
// MLE ??? memory leak?
#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 1e3 + 5;
const int MOVES[4][2] = {{0,1},{0,-1},{1,0},{-1,0}};

int graph[MN][MN];
queue<pair<int, int>> qu;

int main () {
    cin.sync_with_stdio(0); cin.tie(0);
    int t;
    cin >> t;
    for(int q = 0; q < t; q++){
        int n, m, highest = 0, total;
        cin >> n >> m;
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < m; j++) { // m?
                cin >> graph[i][j];
            }
        }
        for(int a = 0; a < n; a++ ){
            for (int b = 0; b < m; b++) {
                if (!graph[a][b]) continue; // else run bfs
                while(!qu.empty()) qu.pop(); // empty the queue

                total = 0;
                qu.push(make_pair(a, b));
                while(!qu.empty()) {
                    int x = qu.front().first;
                    int y = qu.front().second;
                    qu.pop();
                    total += graph[x][y];
                    graph[x][y] = 0; // visited
                    for(auto posMove: MOVES){
                        int x1 = posMove[0];
                        int y1 = posMove[1];
                        if (x1 + x < 0 || x + x1 >= n || y + y1 < 0 || y + y1 > m) continue; // i forgor
                        if (graph[x + x1][y + y1]) { // non 0 value
                            qu.push(make_pair(x + x1, y + y1));
                        }
                    }
                }
                if (total > highest) highest = total;
            }
        }
        cout << highest << endl;
    }
    return 0;
}

