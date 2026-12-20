// https://dmoj.ca/problem/wc16c4s2
// Rand problem, 64M limit might hurt
// I feel like I might MLE so dfs thus not needing vis[MN][4] for bfs?
// A reset of vis is require then since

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
const int MN = 1e5+3;
const int MOD = 1e9 + 7;

vector<pair<int, int>> adj[MN]; // {time, node2}
bool vis[MN];
int loc[MN]; // loc[i] is the location type of node i

int dfs(int node, int time, int location) {
    // cout << "at " << node << " "  << time << " " << location << endl;
    if(location == 4) {
        // cout << "at loc 4!!" << "at " << node << " "  << time << " " << location << endl;
        return time;
    }
    int best = -1;
    for(auto [t, node2]: adj[node]) {
        // cout << "look " << node2 << endl;
        if(vis[node2]) continue;
        vis[node2] = true;
        int newLoc = location + (loc[node2]==location+1);
        best = max(dfs(node2, t+time, newLoc), best);
        vis[node2] = false;
    }
    return best;
}

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, M;
    cin >> N >> M;
    for(int i = 0; i < N; i++) cin >> loc[i];
    for(int i = 0; i < M; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        a--; b--; // 0 indexed
        adj[b].push_back({c, a});
        adj[a].push_back({c, b});
    }
    for(int i = 0; i < N; i++) {
        cout << "node: " << i << " | ";
        for(auto [a,b]: adj[i]) {
            cout << "{" << a << ", " << b << ", " << loc[b] << "}, ";
        }
        cout << endl;
    }
    cout << dfs(0, 0, 0) << endl;
    return 0;
}
// You need to just AC more