// https://cses.fi/problemset/task/1192

// why WA ?
#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define pb(x) push_back(x)
#define mp(x, t) make_pair(x, t)
using namespace std;
const int INF =  0x3f3f3f3f;
// const int INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 1e3 + 5;
const int MOVES[4][2] = {{1, 0},{-1, 0},{0, 1},{0, -1}};

bool vis[MN][MN];
int graph[MN][MN];
int N, M, ans;
void bfs(int startx, int starty){
    queue<pair<int, int>> qu;
    qu.push(mp(startx, starty));
    while(!qu.empty()) {
        int x = qu.front().first;
        int y = qu.front().second;
        qu.pop();
        if (vis[x][y] == true) continue;
        vis[x][y] = true;
        for (auto moves: MOVES) {
            int nextx = x + moves[0];
            int nexty = y + moves[1];
            if (nextx < 0 || nexty < 0 || nexty >= M || nextx >= N) continue; // out of bounds
            if (graph[nextx][nexty] == 1) continue; // wall
            qu.push(mp(nextx, nexty));
        }
    }
}

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    char temp;
    cin >> N >> M;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            cin >> temp;
            if (temp == '#') graph[i][j] = 1;
            else graph[i][j] = 0;
        }
    }
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if(graph[i][j] == 1 || vis[i][j] == true) continue;
            bfs(i, j);
            ans++;
        }
    }
    cout << ans << "\n";
    return 0;
}
// You need to just AC more (this is now free motivation)