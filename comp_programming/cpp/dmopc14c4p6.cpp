// https://dmoj.ca/problem/dmopc14c4p6

// I should be studying for the Physics test tomorrow
// Is it meet in the middle? It's Divide and Conquer, same thing

// No it's not standardized, some things are inclusive and others are exclusive
// DP down -  Inclusive of self eg. if dpDown[i] = 3, there are 3 nodes including itself in the longest path down
// DP up - self exclsuive
// Longest / second longest - self inclusive
 
// Stuff
#include <bits/stdc++.h>
#define pb push_back // free macros
#define ll long long
#define make_pair mp
#define endl "\n"
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 5e5 + 5;

// dpDown is the len of the longest path below dpDown[i]
int dpDown[MN], dpUp[MN]; // dp States are is dpDown[i] is the len(longest path below i) and dpUp[i] is the len(longest path above i)
pair<int, int> longest[MN][2]; // stores the 2 longest (children branches) used later for dpUp {<first longest, node>, <second longest, node>}
bool vis[MN]; // visited array for standard GT
vector<int> adj[MN]; // adj list

void dfsDown(int node, int parent){
    // dpDown[node] = 1; // base case
    int max_path_len = 0;
    for (int next_node: adj[node]) {
        if(next_node == parent) continue;
        dfsDown(next_node, node);
        // dpDown[node] = max(dpDown[node], dpDown[next_node] + 1); // just get the highest value
        max_path_len = max(max_path_len, longest[next_node][0].first + 1);
        if (max_path_len > longest[node][0].first) {
            // shift back to second longest
            longest[node][1] = longest[node][0]; // Length of second longest path
            // True longest
            longest[node][0] = {dpDown[next_node] + 1, next_node}; // Length of longest path, Which child contains the path
        }
        else if (max_path_len > longest[node][1].first) {
            longest[node][1] = {dpDown[next_node] + 1, next_node};
        }
    }
}

// BFS > dfs
// I guess what I learned is that BFS is good when the parent affect it's children
// And DFS is good when the children affect the parent.
void dfsUp(int root) {
    queue<int> qu; // node, parent
    int vis[MN];
    vis[root] = true;
    qu.push(root);
    while (!qu.empty()) {
        int node = qu.front();
        qu.pop();
        // cout << "At node " << node << endl;

        for (int next_node: adj[node]) {
            if(vis[next_node]) continue;
            vis[next_node] = true;
            int pos_longest = 0; // a possible longest path, is a off shoot, not going through the parent and up
            // instead its the largest path that goes through another of it's parent's children
            if (next_node != longest[node][0].second) pos_longest = longest[node][0].first; // Can't go down it's own branch
            else if (longest[node][1].second) pos_longest = longest[node][1].first; // if another path (thats the 2nd longest) exists consider it
            dpUp[next_node] = max(pos_longest, dpUp[node] + 1); // max the possible longest path and it's parent + 1

            qu.push(next_node);
        }
    }
}

int main () {
    cin.sync_with_stdio(0); cin.tie(0);
    int a, b, n;
    cin >> n;
    for (int i = 0; i < n - 1; i ++) {
        cin >> a >> b;
        adj[a].pb(b);
        adj[b].pb(a);
    }
    dfsDown(1, -1);
    dfsUp(1);

    for (int i = 1; i <= n; i++) {
        cout << max(longest[i][0].first, dpUp[i] + 1) << endl;
    }

    // cout << "DP down"; for(int i = 1; i <= n; i++) cout << " " << dpDown[i];
    // cout << endl;

    // cout << "DP up  "; for(int i = 1; i <= n; i++) cout << " " << dpUp[i];
    // cout << endl;

    // cout << "Longest "; for(int i = 1; i <= n; i++) cout << " " << longest[i][0].first;
    // cout << endl;

    // cout << "Second longest "; for(int i = 1; i <= n; i++) cout << " " << longest[i][1].first;
    // cout << endl;

    return 0;
}



/*
9
1 5
2 5
3 5
4 5
4 6
1 9
5 7
7 8

         1
        / \
        |  9
     -- 5 -- --
    /   |   \  \
   2    3    4  7
             |  |
             6  8

*/