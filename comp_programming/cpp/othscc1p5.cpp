// https://dmoj.ca/problem/othscc1p5
// I should solve every problem . . . (I'm not going to D: )

// frick it may need dp???

// O(N^2) or (N^2)logN?

// O(KN^2logN) damn

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 2e3;

int adj[MN][MN], dist[MN][MN]; // adj matrix
int make[MN], numLoc[MN];
vector<int> loc[MN];
int N, M, K;

void dijkstra(int start) {
    memset(dist[start], INF, sizeof(dist[start]));

    priority_queue<pair<int, int>> pq;
    pq.push({start, 0});
    dist[start][start] = 0;

    while(!pq.empty()) {
        auto[node, dis] = pq.top();
        cout << "node " << node <<  " " << dis << endl;
        pq.pop();
        if(dist[start][node] < dis) continue;
        for(int i = 0; i < N; i++) {
            if(adj[node][i] > 0) { // there is a path
                int nxtDist = adj[node][i] + dis;
                if(nxtDist >= dist[start][i]) continue;
                dist[start][i] = nxtDist;
                pq.push({i, nxtDist});
            }
        }
    }
}
int dp[MN][33]; // The min time to get up to the ith item while being at node j

int main() {
    cin.sync_with_stdio(0); cin.tie(0);

    cin >> N >> M >> K;
    memset(adj, -INF, sizeof(adj));

    for(int i = 0; i < K; i++) cin >> make[i];
    for(int i = 0; i < K; i++) cin >> numLoc[i];
    for(int i = 0; i < K; i++) {
        for(int j = 0; j < numLoc[i]; j++) {
            int a;
            a--;
            loc[i].pb(a);
        }
    }

    for(int i = 0; i < M; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        a--;
        b--;
        adj[b][a] = c;
        adj[a][b] = c;
    }

    for(int i = 0; i < N; i++) dijkstra(i);

    memset(dp, INF, sizeof(dp));
    // DP AHHHHHHHHHHHHHHHHHHhh
    dp[0][0] = make[0]; // make the first item
    // go to the first item
    for(auto location: loc[0]) {
        dp[0][location] = dist[0][location];
    }

    for(int i = 1; i < K; i++) {
        for(int j = 0; j < N; j++) {
            if(dp[i][j] != INF) dp[i][j] = dp[i-1][j] + make[i]; // stay and make item
        }
        for(int j = 0; j < N; j++) {
            // go to the location
            for(auto location: loc[i]) {
                dp[i][location] = max(dp[i][location], dp[i-1][j] + dist[location][j]);
            }
        }
    }
    int best = INF;
    for(int i = 0; i < N; i++) {
        best = min(dp[K-1][i], best);
    }
    cout << best << endl;

    return 0;
}
// You need to just AC more