// https://codeforces.com/contest/2295/problem/F
// modified bfs?
// um O(M^2 will likely fail)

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
const int MN = 2e5+5;
const int MOD = 1e9 + 7;

int h[MN], dist[MN];
vector<int> adj[MN];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int T;
    cin >> T;
    for(int t = 0; t < T; t++) {
        
        int n, m, s;
        cin >> n >> m >> s;
        for(int i = 1; i <= n;i++) cin >> h[i];
        for(int i = 0; i <= n+1; i++) adj[i].clear();
        for(int i = 0; i < m; i++) {
            int a, b;
            cin >> a >> b;
            adj[a].push_back(b);
            adj[b].push_back(a);
        }
        queue<int> q;
        q.push(s);
        for(int i = 0; i <= n+1; i++) dist[i] = -1;
        dist[s] = 0;
        while(!q.empty()) {
            int b = q.front();
            q.pop();
            for(int i = 0; i < adj[b].size(); i++) {
                int b2 = adj[b][i];
                if(h[b] >= h[b2] && (dist[b2] == -1 || dist[b2] > dist[b]+1)) {
                    dist[b2] = dist[b]+1;
                    q.push(b2);
                }
                for(int j = 0; j < adj[b2].size(); j++) { 
                    int b3 = adj[b2][j];
                    // cout << "checksum " << b << " bounce " << b2 << " to " << b3 << " | " << (h[b3]-h[b])  << " " << ( h[b]-h[b2]) << endl;
                    if(h[b3]-h[b] <= h[b]-h[b2] && h[b] >= h[b2] && (dist[b3] == -1 || dist[b3] > dist[b]+1)) {
                        // cout << "passes" << endl;
                        dist[b3] = dist[b]+1;
                        q.push(b3);
                    }
                }
            }
        }
        for(int i = 1; i <= n; i++) {
            cout << dist[i] << " ";
        }
        cout << endl;
    }

    return 0;
}
// You need to just AC more


/*
1
3 2 1
10 7 12
1 2
2 3


*/