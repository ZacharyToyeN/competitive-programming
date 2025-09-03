// https://dmoj.ca/problem/dmopc18c6p3
// there can be at most N - 1 connections + 1 for the possibly removed edge
// Nodes with no roads can be disregarded so it's N - (nodes to no edges) - 1 (+1 for possible removed edge)
// indexing :(
#include <bits/stdc++.h>
using namespace std;

const int MN = 200000 + 5;
const int INF = 0x3f3f3f3f;
vector<int> adj[MN];
bool vist[MN];

int main () {
    cin.sync_with_stdio(0); cin.tie(0); // freedom from scanf
    int N, M, groups = 0;
    cin >> N >> M;
    for (int i = 0; i < M; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    // find the number of isolated groups
    for (int i = 1; i <= N; i++) {
        if (vist[i] == false) {
            // run bfs
            queue<int> qu;
            qu.push(i);
            while (qu.empty() == false) {
                int node = qu.front();
                qu.pop();
                for (int nextNode : adj[node]) {
                    if (vist[nextNode]) continue;
                    vist[nextNode] = true;
                    qu.push(nextNode);
                }
            }
            groups++;
        }
    }
    if (N - groups >= M - 1) cout << "YES\n"; //(-1)
    else cout << "NO\n";
    return 0;
}


/*
N M
5 7
1 2
1 3
1 4
1 5
4 5
2 3
3 5
*/