// https://dmoj.ca/problem/ccc07s3

// dp hurts me
// still can't AC 7p problems

// not full caps, I can definitely read

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 1000;

vector<int> adj[100001]; // please dont be too big
int vis[100001];

void dijkstra(int start) {
    priority_queue<pair<int, int>> pq;
    vis[start] = 0;
    pq.push({0, start});
    while (!pq.empty()) {
        auto[dist, node] = pq.top();
        // cout << "Node " << node << " dist " << dist << endl;
        pq.pop();
        if (dist > vis[node]) continue;
        for (auto next: adj[node]) {
            // cout << "Next " << next << endl;
            if (dist+1 >= vis[next]) continue;
            vis[next] = dist+1;
            pq.push({dist + 1, next});
        }
    }
}

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, a, b;
    cin >> N;
    for (int i = 0; i < N; i++) {
        cin >> a >> b;
        adj[a].pb(b);
    }

    while(a != 0 && b != 0) {
        cin >> a >> b;
        if (a == 0 || b == 0) break;
        for (int i = 0; i < 100000; i++) vis[i] = INF;
        dijkstra(a);
        if (vis[b] != INF) cout << "Yes " << vis[b]-1 << endl;
        else cout << "No"<< endl;
    }

    return 0;
}
// You need to just AC more (this is now free motivation)


/*

6
1 2
2 3
3 4
10 11
100 10
11 100
1 4
2 3
0 0

*/