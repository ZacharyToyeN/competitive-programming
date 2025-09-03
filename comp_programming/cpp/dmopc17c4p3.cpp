// https://dmoj.ca/problem/dmopc17c4p3

// Attempt 4, use 2BFS correctly
// I can't think of anything else so this is the only thing that could probably work with less time complexity


#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 1e5 + 4;


vector<pair<int, int>> adj[MN]; // node, dist
int output[4];
int dist[MN];
bool vis[MN];

// node, longest, second longest
pair<int,int> bfs(int start) {
    for (int i = 0; i < MN;i++) {
        dist[i] = INF;
        vis[i] = false;
    }
    queue<int> qu; // remember to *-1 because its by max
    qu.push(start); // node, parent
    dist[start] = 0;

    while (!qu.empty()) {
        int node = qu.front();
        qu.pop();

        for (auto [node2, dist2]: adj[node]) {
            // cout << "dist2 " << dist2 << " node2 " << node2 << endl;
            if (dist[node2] != INF) continue; // if the dist is greater than dont
            dist[node2] = dist2 + dist[node];
            // cout << "dist node 2  is  " << dist[node2] << endl;
            qu.push(node2);
        }
    }

    // for (int i = 1; i <= 4; i++) cout << "dist "  << dist[i] << endl;

    int high = -1, hnode = -1;
    for (int i = 1; i < MN; i++){

        if(dist[i] == INF) continue;
        // cout << "dist of " << i << " is "<< dist[i] << endl;
        if (dist[i] > high) {
            high = dist[i];
            hnode = i;
        }
    }

    return {high, hnode};
}



int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N;
    cin >> N;
    for (int i = 1; i < N; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        adj[a].push_back({b, c});
        adj[b].push_back({a, c});
    }

    int high = 0, second = -1, hEnd = -1;

    auto [useless, farNode] = bfs(1);


    // find second longest

    for (int i = 0; i < MN;i++) {
        dist[i] = INF;
        vis[i] = false;
    }
    queue<int> qu;
    qu.push(farNode);
    dist[farNode] = 0;

    while (!qu.empty()) {
        int node = qu.front();
        qu.pop();

        for (auto [node2, dist2]: adj[node]) {
            // cout << "dist2 " << dist2 << " node2 " << node2 << endl;
            if (dist[node2] != INF) continue; // if the dist is greater than dont
            dist[node2] = dist2 + dist[node];
            // cout << "dist node2 is " << dist[node2] << endl;
            qu.push(node2);
        }
    }

    int dhigh = -1, dsecond = -1;
    for (int i = 1; i < MN; i++){

        if(dist[i] == INF) continue;
        // cout << "dist of " << i << " is "<< dist[i] << endl;
        if (dist[i] > dhigh) {
            dsecond = high;
            dhigh = dist[i];
        }
        else if(dist[i] > dsecond) {
            dsecond = dist[i];
        }
    }
    cout << dsecond << endl;


    return 0;
}
// You need to just AC more (this is now free motivation)


/*
4
1 2 1
1 3 1
1 4 1
*/