// https://dmoj.ca/problem/dpg
// I've been slacking, interval dp makes me feel stupid

// looks like tree dp
// I'm scared of interval dp, even after reading the editioral for ccc16s4 I don't understand
// Damn bitmask doesn't work because I don't have 1e5 bits in a int (i think)?
// G  does not contain directed cycles. is probably important
// N^2 ??

#include <bits/stdc++.h>
#define ll long long
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 1e5 + 5;

vector<int> adj[MN];
int n, edges, longest[MN];
bool visited[MN];
int dp[MN];
// making me 'learn' dfs :(
// void dfs(int cur_node, int length) {
//     visited[cur_node] = true;
//     for (auto next_node: adj[cur_node]) {
//         if(visited[next_node] == false) {dfs(next_node, length += 1);} // recursion
//     }
//     if(length > longest[cur_node]) {
//         longest[cur_node] = length;}
// }
int dfs(int cur_node) {
    if (dp[cur_node]) return dp[cur_node]; // already visited, also it provides the longest path length you can take from that node
    for (int i = 0; i < adj[cur_node].size(); i++) { // for each node in
        dp[adj[cur_node][i]] = dfs(adj[cur_node][i]); // commit recusion
        dp[cur_node] = max(dp[adj[cur_node][i]] + 1, dp[cur_node]); // Longest path length to get to the ith child + 1 VS current longest len
    }
    return dp[cur_node];
}

int main () {
    cin.sync_with_stdio(0); cin.tie(0);
    cin >> n >> edges;
    for (int i = 0; i < edges; i++) {
        int a, b;
        cin >> a >> b; // 1 based indexing being 1 based indexing
        a--;b--;
        adj[a].push_back(b); // 1 directional
    }
    // reset visited
    for (int i = 0; i < n; i++){
        dfs(i); // start dfs on the node to a total len of 0;
    }
    int maxi = 0;
    for (auto path_len: dp){
        maxi = max(maxi, path_len);
    }
    cout << maxi << "\n";

    // cout << "Ringing up the adj array \n";
    // for (int i = 1; i <= n; i++){
    //     cout << "\n" << i << " ";
    //     for (int j = 0; j < adj[i].size(); j++) {
    //         cout << adj[i][j] << " ";
    //     }
    // }
    // cout << endl;
    return 0;
}