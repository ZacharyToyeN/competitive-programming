// https://dmoj.ca/problem/seed5

// min flow because uh . . .
// The question is what are the edge weights

// Idea:
// Max flow algorithm
// After some thinking, outgoing edges should have a flow value equal to the cost to remove the node
// It just seems to work in my drawings.
// Also there must be a source that isn't 1, because ship 1 can be destoryed
// Let this be node 0, which connects to ship 1

// must regulate flow in and out of nodes, there is a max flow of energy level (that can leave a node)
// Maybe works?

// Hopefully a cleaner and more efficent implementation than my solution to ccc11s4

#include <bits/stdc++.h>


using namespace std;
const int INF = 0x3f3f3f3f;
const int MN = 100 + 5;


// parent stores the reverseE edges index for the parent node to get the correct edge
int energy[MN], parent[MN], flowAmt[MN];
// energy[i] and reverseE[i] store the capacity left for incoming and outgoing energy respectively.
int reverseE[MN];
// adj[i] = {j, f, r} i connects to j, with a remaining flow capacity of f, and the reverseE edge is at position r in adj
vector<array<int, 4>> adj[MN]; // This is much nicer. . .

// Starts at 0, ends at e
int bfs(int e) {
    // cout << "starting" << endl;
    memset(parent, -1, (int)sizeof(parent));
    memset(flowAmt, INF, (int)sizeof(flowAmt));
    queue<int> qu;
    qu.push(0);
    parent[0] = -2;
    while(!qu.empty()) {
        int node = qu.front();
        qu.pop();
        for(auto [node2, cap2, rev2, isRev2]: adj[node]) {
            if(parent[node2] != -1) continue; // already visited
            if(cap2 == 0) continue; // no capacity left
            if(!isRev2 && energy[node2] == 0) continue; // max flow through node reached
            else if(isRev2 && reverseE[node2] == 0) continue; // max flow through node reached reverseE direction

            parent[node2] = rev2;
            flowAmt[node2] = min(cap2, flowAmt[node]);
            if(!isRev2) flowAmt[node2] = min(flowAmt[node2], energy[node2]);
            else if(isRev2) flowAmt[node2] = min(flowAmt[node2], reverseE[node2]);
            qu.push(node2);
        }
    }
    if(parent[e] == -1 || flowAmt[e] == 0) return 0;
    int diff = flowAmt[e];
    int prevNode = e;

    while(prevNode) { // While It's not the source node. (0)
        // cout << prevNode << endl;
        // node2 -> prevNode
        // The edge between the prevNode and the node it came from
        auto [node2, cap2, rev2, isRev2] = adj[prevNode][parent[prevNode]];
        // But this is the reverseE edge so increase it
        adj[prevNode][parent[prevNode]][1] += diff;
        energy[prevNode] -= diff;
        reverseE[node2] += diff;

        // Then decrease the edge from the node it came from to prevNode
        adj[node2][rev2][1] -= diff;
        prevNode = node2;
    }

    return flowAmt[e];
}

void cnt(int a, int b) {
    adj[a].push_back({b, energy[a], (int)adj[b].size(), 0});
    adj[b].push_back({a, 0, (int)adj[a].size() - 1, 1});
}

int main() {
    cin.tie(0);
    cin.sync_with_stdio(0);
    // 1-Based indexing for nodes
    int N, M;
    cin >> N;
    for(int i = 1; i < N; i++) {
        cin >> energy[i];
        reverseE[i] = energy[i];
    }
    energy[N] = INF;
    reverseE[N] = INF;
    cin >> M;
    for(int i = 0; i < M; i++) {
        int a, b;
        cin >> a >> b;
        cnt(a, b);
    }
    energy[0] = energy[1];
    reverseE[N] = energy[0];
    // A max of energy[1] energy, instead of energy[1] * num connections output is possible
    cnt(0, 1);

    int prevAns = -1;
    int ans = 0;
    while(prevAns != 0) {
        prevAns = bfs(N);
        ans += prevAns;
    }

    cout << ans << endl;

    // for(int i = 0; i <= N; i++) {
    //     cout << "Incoming energy cap for " << i << ": " << energy[i] << endl;
    // }
    // for(int i = 0; i <= N; i++) {
    //     cout << "Outgoing energy cap for " << i << ": " << reverseE[i] << endl;
    // }
    return 0;
}
/*
3
4
3
2
1 2
2 3

output
3



8
10
4
9
5
3
2
10

11
1 2
2 8
2 4
4 8
1 5
5 2
5 6
6 4
1 7
7 3
3 6
*/