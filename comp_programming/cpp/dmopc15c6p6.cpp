// https://dmoj.ca/problem/dmopc15c6p6
// Look at this person, they can't even solve 7p problems (-.- )

// adj arr + bfs
// I'm guessing time complexity is O(N^2MlogN)
// for running bfs, N times

// vs code, me vs my garbage code
// annddd I didn't write my algorithm correctly (should be dijkstras)
#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 1500 + 3;

vector<int> adj[MN];
set<int> ans[MN];
int vis[MN];

void bfs(int start, int maxDist) {
    cout << "STARTING " << start+1 << endl;
    priority_queue<pair<int, int>> pq;
    vis[start] = 0;
    pq.push(mp(0, start));
    while (!pq.empty()) {
        int dist = pq.top().first;
        int node = pq.top().second;
        pq.pop();
        cout << "Node " << node << " dist " << dist << endl;
        for (int next: adj[node]) {
            cout << "start " << start+1 << " next" << next+1 << " dist " << dist << endl;
            if (vis[next] <= dist) continue;
            cout << "Next is " << next+1 << " " << start+1 << endl;
            dist++;
            vis[next] = dist;
            ans[start].insert(next);
            if (dist < maxDist) pq.push({dist, next});
        }
    }
}

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int M, N, K, a, b;
    cin >> N >> M >> K;
    for (int i = 0; i < M; i++) {
        cin >> a >> b;
        a--;
        b--;
        adj[a].pb(b);
        adj[b].pb(a);
    }
    for (int i = 0; i < N; i++) {
        for (int z = 0; z < MN; z++) vis[z] = INF;
        bfs(i, K);
    }
    // type adj[i] instead of ans[i] dammit :(
    for (int i = 0; i < N; i++) cout << ans[i].size() + 1 << endl; // +1 for self I guess
    for (int i = 0; i < N; i++) {
        cout << "Looking at " << i+1 << " size is " << ans[i].size() << endl;
        for (int j: ans[i]) {
            cout << j+1 << " ";
        }
        cout << endl;
    }

    return 0;
}
// You need to just AC more (this is now free motivation)
// vs code, me vs my garbage code
// now no confidence

/*
10 8 1
1 2
2 3
3 4
4 5
5 7
5 8
5 9
5 10


6 8 100
1 2
1 3
1 4
1 5
5 4
5 3
5 2
5 6




15 15 2
1 2
2 3
3 4
4 5
5 6
6 7
7 8
8 9
9 10
10 11
11 12
12 13
13 14
14 15
7 9

1 - 2 - 3 - 4 - 5 - 6 - 7 - 8 - 9 - 10 - 11 - 12 - 13 - 14 - 15
                         \-----/
3   3   4   4   4   4   5   4   4   5    4    4    4    4    3 OUTPUT
3   4   5   5   5   6   6   5   6   6    5    5    5    4    3 SHOUD BE
*/