// https://dmoj.ca/problem/qccp1
// Game theory stuff
// BFS graph theory backwards with losing and winning states????
// dfs needed

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 1e6 + 5;

vector<pair<int, int>> adj[MN];
int required; // colors required by graph
unordered_map<char, int> color_conversion = {{'r', 1},{ 'o', 2},{ 'y', 3},{ 'g', 4},{ 'b', 5},{ 'i', 6},{ 'v', 7}};
// Let, r: 1, o: 2, y: 3, g: 4, b: 5, i: 6, v: 7
// adj is at adj[i] there are connections to j: for j in i, and it's next node, color in form of number.
bool visited[MN];
int dp[MN];

pair<int, int> dfs(pair<int, int> inputted) {
    int parent = inputted.first;
    int colorSet = inputted.second;

    // visited[parent] = true;
    int losing_states = 0; // counts losing states from parent node
    for (auto nextEdge: adj[parent]) {
        int nextNode = nextEdge.first;
        int nextColor = nextEdge.second;
        if (visited[nextNode]) continue;
        visited[nextNode] = true;
        pair<int, int> returned = dfs(make_pair(nextNode, colorSet | 2 << nextColor));
        if (!returned.first) losing_states++;
        if (returned.second == required) {
            dp[parent] = 1;
            return make_pair(nextNode, colorSet); // auto win
        }
    }
    if (losing_states == 0) {
        dp[parent] = 0;
        return make_pair(0, colorSet); // it's a loss as you can't move
    }
    else {
        dp[parent] = 1;
        return make_pair(parent, colorSet);
    }

}

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, M, a, b;
    char color;
    cin >> N >> M;
    for (int i = 0; i < M; i++) {
        cin >> a >> b >> color;
        adj[a].push_back(make_pair(b, color_conversion[color]));
        required |= (2 << color_conversion[color]);
    }
    visited[1] = true;
    dfs(make_pair(1, 0));
    if (dp[1]) cout << "piddddgy" << endl;
    else cout << "deruikong" << endl;

    // for (int i = 1; i <= 4; i++) {
    //     cout << "dp " << i << ": " << dp[i] << endl;
    // }
    return 0;
}