// https://dmoj.ca/problem/dwite11c2p4
// nvm its tree dp

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MOVES[4][2] = {{0,1},{0,-1},{1,0},{-1,0}};
const int MN = 1001;
const int MOD = 1e9 + 7;

vector<int> adj[MN];

int dfs(int node) {
    if(!adj[node].size()) return 1;
    int s = adj[node].size();
    int vals[MN];
    for(int i = 0; i < (int)adj[node].size(); i++) vals[i] = dfs(adj[node][i]);
    sort(vals, vals+adj[node].size());
    // for(int i = 0; i < adj[node].size(); i++) cout << vals[i] << " ";
    // cout << endl;
    for(int i = 0; i < (int)adj[node].size(); i++) s = max(s, (int)adj[node].size()-i-1+vals[i]);
    // cout << "s: " << s << endl;
    return s;
}

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    for (int t = 0; t < 5; t++) {
        for(int i = 0; i < MN; i++) adj[i].clear();
        int n;
        cin >> n;
        for(int i = 0; i < n-1; i++) {
            int a, b;
            cin >> a >> b;
            adj[a].push_back(b);
        }
        cout << dfs(0) << endl;
    }

    return 0;
}

// it's optimal to complete one subtree at a time rather than starting multiple?
// so from the ground up
// dp state: dp[i] is max qu len for the subtree rooted at i
// dp transition for n childern:
// dp[i] = max of [n-1+dp[child1], n-2+dp[child2]... 0+dp[childn]], where dp[child1] < dp[child2] ... < dp[childn]
// base case: no childern, return 1
// just recuvise down, which will be dfs
// time complexity is O(n^3logn)? dfs * sort