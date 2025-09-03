// https://dmoj.ca/problem/ccc11s4
// Max flow/Min cut

// Idea:

// create a ss and a source for every blood type
// The path from ss to each source is the amount of [blood type] there is
// Same thing for patients except super sink and sinks.

// Then connect all possible blood types to their respective donor with any flow amount >= the amount of blood of that type???

#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <cstring>

using namespace std;

const int MN = 20;
const int INF = 0x3f3f3f3f;

// blood bag
// O-: 0, O+: 1, A-: 2, A+: 3, B-: 4, B+: 5, AB-: 6, AB+: 7
// patient
// O-: 8, O+: 9, A-: 10, A+: 11, B-: 12, B+: 13, AB-: 14, AB+: 15
// Super Source: 16
// Super Sink: 17
vector<pair<int, int>> adj[MN], reverse[MN];
vector<pair<int, int>> path[MN]; // the path taken, 1 is forwards, 0 is reverse
// path[i] is used to save the path to get to node i, required to increase/decrease the reverse edges in the end
int flowAmt[MN]; // the amount of flow

void connect(int a, int b, int f = INF) {
    adj[a].push_back({b, f});
    reverse[b].push_back({a, 0});
}



int bfs(int s = 16, int e = 17) {

    // for(auto [a,b]: adj[s]) cout << a << ", " << b << endl;

    for(int i = 0; i < MN; i++) path[i].clear(); // the path taken
    memset(flowAmt, INF, sizeof(flowAmt));
    queue<int> qu;
    qu.push(s);

    while(!qu.empty()) {
        int node = qu.front();
        // cout << "node " << node << endl;
        qu.pop();
        if(node == e) break; // found the end
        // cout << "flow amt " << flowAmt[node] << endl;
        for(auto [node2, flow2]: adj[node]) {
            // if(node == s) cout << "node2 " << node2 << " flow2 " << flow2 << endl;
            if(flow2 == 0) continue; // there is no flow possible
            if(flowAmt[node2] != INF) continue; // already visited
            flowAmt[node2] = min(flow2, flowAmt[node]);
            path[node2] = path[node];
            path[node2].push_back({node, 1});
            qu.push(node2);
        }
        for(auto [node2, flow2]: reverse[node]) { // checking reverse edges
            if(flow2 == 0) continue; // there is no reverse flow
            if(flowAmt[node2] != INF) continue;
            flowAmt[node2] = min(flow2, flowAmt[node]);
            path[node2] = path[node];
            path[node2].push_back({node, 0});
            // cout << "checking rev " << node << " to " << node2 << " | flow amount " << flow2 << endl;
            qu.push(node2);
        }
    }
    if(path[e].size() == 0) return 0;

    // Really bad time complexity . . . vectors of pointers to ints/pair<int, int> would probably be faster
    // Don't feel like reworking my labels, but can use negatives are reverse nodes because of 0 being a node.
    int diff = flowAmt[e];
    int lastNode = e; // last node in the path
    for(int i = path[e].size() - 1; i >= 0; i--) {
        int multipler = 1; // add to the reverse edge or subtract.
        int node = path[e][i].first;
        if(path[e][i].second == 0) {
            multipler = -1;
            // swap node and last node if reversed.
            int temp = node;
            node = lastNode;
            lastNode = temp;
        }

        bool good = false;
        // cout << "Backtrack " << node << " to " << lastNode << endl;
        for(int i = 0; i < adj[node].size(); i++) {
            auto [node2, flow2] = adj[node][i];
            if(node2 == lastNode) {
                // if(diff == 2 && path[e].size() == 7) cout << "Flow between " << node << " to " << lastNode << " is " << flow2 << " - " << diff << endl;
                adj[node][i].second -= diff * multipler;
                good = true;
            }
        }
        if(!good) cout << "FAILED TO DECREASE PATH: " << node <<  ", " << lastNode << endl;
        good = false;
        for(int i = 0; i < reverse[lastNode].size(); i++) {
            auto [node2, flow2] = reverse[lastNode][i];
            if(node2 == node) {
                // if(diff == 2 && path[e].size() == 7) cout << "RFlow between " << node << " to " << lastNode << " is " << flow2 << " + " << diff * multipler << endl;
                reverse[lastNode][i].second += diff * multipler;
                good = true;
            }
        }
        if(!good) cout << "FAILED TO DECREASE RPATH: " << lastNode <<  ", " << node << endl;
        lastNode = path[e][i].first;
    }

    // for(auto[a,b]: path[e]) cout << "Path: " << a << " rev: " << b << endl;
    // if(path[e].size() == 3 && path[e][1].first == 6) {
    //     for(int i = 0; i <= 17; i++) {
    //         cout << "Max Flows for " << i << endl;
    //         for(auto [a,b]: adj[i]) cout << a << ", " << b << endl;
    //     }

    //     for(int i = 0; i <= 17; i++) {
    //         cout << "Flows for " << i << endl;
    //         for(auto [a,b]: reverse[i]) cout << a << ", " << b << endl;
    //     }
    // }

    return diff;
}
int vals[MN];
int main () {
    int a;
    for(int i = 0; i < 8; i ++) {
        cin >> a;
        // adj[16].push_back({i, a});
        connect(16, i, a);
        vals[i] = a;
    }
    for(int i = 8; i < 16; i ++) {
        cin >> a;
        // adj[i].push_back({17, a});
        connect(i, 17, a);
        vals[i] = a;
    }

    // O- connects to all
    for(int i = 8; i < 16; i++) connect(0, i, vals[0]);
    // O+ connets to all positive types
    for(int i = 9; i < 16; i+=2) connect(1, i, vals[1]);

    // A-
    connect(2, 10, vals[2]); // A- to A-
    connect(2, 11, vals[2]); // A- to A+
    // A+
    connect(3, 11, vals[3]); // A+ to A+
    // B-
    connect(4, 12, vals[4]);
    connect(4, 13, vals[4]);
    // B+
    connect(5, 13, vals[5]);


    // Connect AB- in reverse (already connect to O type)
    for(int i = 2; i < 8; i+=2) connect(i, 14, vals[i]); // because AB patients can take any type
    // Connect AB+ in reverse (already connect to O type)
    for(int i = 2; i < 8; i++) connect(i, 15, vals[i]);

    // Now the answer is the max flow between 16 and 17.
    // The question is how . . .

    // for(int i = 0; i <= 17; i++) {
    //     cout << "Max Flows for " << i << endl;
    //     for(auto [a,b]: adj[i]) cout << a << ", " << b << endl;
    // }

    int ans = 0;
    int augFlow = -1; // augmenting path flow
    int cnt = 0;
    while(augFlow != 0) {
        augFlow = bfs();
        ans += augFlow;
        // cout << "augFlow: " << augFlow << endl;
        cnt++;
    }
    cout << ans << endl;

    // for(int i = 0; i <= 17; i++) {
    //     cout << "Flows for " << i << endl;
    //     for(auto [a,b]: reverse[i]) cout << a << ", " << b << endl;
    // }

    // for(int i = 0; i <= 17; i++) {
    //     cout << "Max Flows for " << i << endl;
    //     for(auto [a,b]: adj[i]) cout << a << ", " << b << endl;
    // }


    return 0;
}
// You need to just AC more

/*
5 5 3 1 2 11 5 12
2 4 9 2 3 9 7 3

33


2 Type O- patients receive Type O- blood
4 Type O+ patients receive Type O+ blood
3 Type A- patients receive Type A- blood
3 Type A- patients receive Type O- blood
1 Type A+ patient receives Type A+ blood
1 Type A+ patient receives Type O+ blood
2 Type B- patients receive Type B- blood
9 Type B+ patients receive Type B+ blood
5 Type AB- patients receive Type AB- blood
3 Type AB+ patients receive Type AB+ blood
*/