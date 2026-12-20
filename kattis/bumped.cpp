// https://open.kattis.com/contests/i59dq2/problems/bumped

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
const int MN = 50009;
const int MOD = 1e9 + 7;

vector<pair<int, int>> adj[MN];
vector<int> fadj[MN];
int vis[MN], noTicketVis[MN];

int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int n,m,f,s,t;
    cin >> n >> m >> f >> s >> t;
    for(int i = 0; i < m; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        adj[a].push_back({b,c});
        adj[b].push_back({a,c});
    }
    for(int i = 0; i < f; i++) {
        int a, b;
        cin >> a >> b;
        fadj[a].push_back(b);
    }
    for(int i = 0; i < MN; i++) {
        vis[i] = INFL;
        noTicketVis[i] = INFL;
    }

    priority_queue<pair<int, int>> pq;
    pq.push({0,s});
    vis[s] = 0;
    noTicketVis[s] = 0;

    while(!pq.empty()) {
        auto [c, n] = pq.top();
        pq.pop();
        // cout << n << " " << c << endl;
        if(vis[n] != INFL){
            for(auto [n2, c2] : adj[n]) {
                int nc = c+c2;
                if(nc >= vis[n2]) continue;
                vis[n2] = nc;
                noTicketVis[n2] = min(noTicketVis[n2],nc);
                pq.push({nc, n2});
            }
            for(auto n2 : fadj[n]) {
                if(c >= vis[n2]) continue;
                noTicketVis[n2] = c;
                pq.push({c, n2});
            }
        }
        else if(noTicketVis[n] != INFL) {
            for(auto [n2, c2] : adj[n]) {
                int nc = c+c2;
                if(nc >= noTicketVis[n2]) continue;
                noTicketVis[n2] = nc;
                pq.push({nc, n2});
            }
        }
        
    }
    // for(int i = 0; i < n; i++) cout << vis[i] << " ";
    // cout << endl;
    cout << min(vis[t], noTicketVis[t]) << endl;

    return 0;
}
// You need to just AC more

/*
8 11 1 0 5
0 1 10
0 2 10
1 2 10
2 6 40
6 7 10
5 6 10
3 5 15
3 6 40
3 4 20
1 4 20
1 3 30
4 7


*/
