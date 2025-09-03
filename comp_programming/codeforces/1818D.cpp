// https://codeforces.com/contest/1818/problem/D

// cycle dectection, on all nodes with 4+ connetions

// 1 bug I didn't fix during the contest

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 2e3 + 5;

// Looking for connections of 4
bool adj[MN][MN];
int connections[MN];
int ans[MN];
int tails[5];
int dsu[MN];

int find(int a) {
    if (dsu[a] < 0) return a;
    dsu[a] = find(dsu[a]);
    return dsu[a];
}

void merge(int a, int b) {
    a = find(a); b = find(b);
    if (a == b) return;
    if(dsu[a] > dsu[b]) swap(a, b); // heads are negative
    dsu[a] += dsu[b];
    dsu[b] = a;
}

int BFS(int start, bool adj[MN][MN]){ // change to dSU for cycle dectection from bfs because bfs doesn't work

    // queue<int> qu;
    // qu.push(start);
    // while(!qu.empty()) {
    //     int node = qu.front();
    //     for(int next_node = 0; next_node < MN; next_node++) {
    //         if (!adj[node][next_node]) continue;

    //     }

    // }
    int end = -1;
    int visited[MN];
    queue<pair<int, int>> qu; // node, parent for something simliar to dfs but I don't want to write dfs
    qu.push(make_pair(start, start));
    while(!qu.empty()) {
        int node = qu.front().first;
        int parent = qu.front().second;
        cout << "Current node is " << node << endl;
        qu.pop();
        for(int next_node = 0; next_node < MN; next_node++) {
            if (!adj[node][next_node]) continue;
            if(visited[next_node]) continue;
            cout << "Adj to " << next_node << endl;
            cout << (next_node == start) << " " << (parent != start) << endl;
            if (next_node == start || parent != start){ // found a loop && the parent isn't start (then its a straight line)
                cout << "Ending at " << node << endl;
                end = node;
                break;
            }
            visited[next_node] = node;
            qu.push(make_pair(next_node, node));
        }
        if (end != -1) break;
    }

    if (end == -1) return 0;
    int counter = 0; // number of nodes in the cycle...
    while(end != -1 && end != 0) { // fill an array with the nodes that make the loop
        ans[counter] = end;
        end = visited[end];
        cout << visited[end] << endl;
        counter++;
    }
    ans[counter] = start;


    return counter;
}

int main () {
    cin.sync_with_stdio(0); cin.tie(0);
    int T, n, m, a, b;
    cin >> T;
    for(int t = 0; t < T; t++){
        bool adj[MN][MN] = {false}; // adj matrix
        // int connections[MN] = {0};
        // memset(adj, 0, MN*MN*sizeof (int));
        memset(connections, 0, sizeof(connections));
        memset(ans, -1, sizeof(ans));
        memset(tails, -1, sizeof(tails));
        memset(dsu, -1, sizeof(dsu));

        cin >> n >> m;
        for (int i = 0; i < m; i++) {
            cin >> a >> b;
            connections[a]++;
            connections[b]++;
            adj[a][b] = true;
            adj[b][a] = true;
        }
        bool done = false;

        for(int i = 0; i < n; i++) {
            if(connections[i] >= 4){
                // cout << "Run " << t << " node " << i << " has 4 connections" << endl;
                int nodes = BFS(i, adj);
                cout << "Run " << t << " nodes " << nodes << endl;
                if (!nodes) continue; // didn't make a cycle

                // printing the answer
                int cnt = 0;
                for (int j = 0; j < MN; j++ ){ // for the tails keep track of 4 possible tails
                    if (adj[i][j]){ // A cycle should never include more than 2 tails therfor I should only need to track 2
                        tails[cnt] = j;
                        cnt ++;
                    }
                    if(cnt >= 4) break;
                }
                for (int j = 0; j < nodes; j ++) {
                    cout << "Nodes[j]: " << ans[j] << endl;
                    for (int k = 0; k < 4; k ++) {
                        if (ans[j] == tails[k]) {
                            tails[k] = -1; // not a tail
                        }
                    }
                }
                cout << "nodes is " << nodes << endl;
                cout << nodes + 2 << endl; // because of the tail
                for(int j = 0; j < nodes - 1; j ++){
                    cout << ans[j] << " " << ans[j + 1] << endl;
                }
                cnt = 2; // counter now for how many tails are printed.
                for (int j = 0; j < 4; j++) {
                    if (cnt == 0) break;
                    if (tails[j] != -1) {
                        cout << i << " " << tails[j] << endl;
                        cnt++;
                    }
                }
                done = true;
                break;
            }
        }
        if (!done) cout << "NO" << endl;

    }
    cout << "finsiehd" << endl;

    return 0;
}

