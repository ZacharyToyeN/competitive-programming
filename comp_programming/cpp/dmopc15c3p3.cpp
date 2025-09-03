//https://dmoj.ca/problem/dmopc15c3p3
// more brute force using DFS cycle detection ?
// test out bitmasking from that one lesson ?
// just run DFS on every node to see if there are any cycles of 6 that lead back to itself

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 20 + 2;

pair<int, int> edges[MN];
vector<int> adj[MN];
bool notFailing = false;
void dfs (int node, int visited, int parent, int path_length, int start_node) {
    // cout << "Visiting " << node << " Start " << start_node << endl;
    // if (visited & (1 << node)) return; //  its already been visited
    for (int next_node: adj[node]) {
        if (node == parent) continue;
        if (next_node == start_node) {
            // cout << "Back at start " << path_length << endl;
            if (path_length >= 6 - 1) {
                notFailing = true;
                return;
            } // found a end
        }
        if (visited & (1 << next_node)) continue; // already visited
        dfs(next_node, visited | (1 << next_node), node, path_length + 1, start_node);
    }
}

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, M, a, b;
    cin >> N >> M;
    for (int i = 0; i < M; i++) {
        cin >> a >> b;
        edges[i] = mp(a, b);
        adj[a].pb(b);
        adj[b].pb(a);
    }
    for (int i = 1; i <= N; i++) {
        dfs(i, 1 << i, -1, 0, i);
        if (notFailing) break;
    }
    if (notFailing) cout << "YES" << endl;
    else cout << "NO" << endl;

    return 0;
}
// You need to just AC more (this is now free motivation)