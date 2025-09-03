// https://dmoj.ca/problem/dmopc19c3p4

// Cleaner
// It's me or you dmopc19c3p4, I AC or I die

// Tree DP, linear progression courtesy of balint :)
// Tree DP but the tree is on fire, and the DP is on fire, and the leaves are on fire, and the code is on fire, and my garden is on fire. Why am I not good (˃⌓˂)
// I've lost like 110% of my motivation thinking about this problem. . .


// DP state: at rootRed[i]/rootBlue[i] there are that many valid subgraphs, (in the subtree of everything below it in the graph).
// Transition: product(of all children) then if (!colour[node]) - 1; for both red and blue
// Also if (!colour[node]) subtract it from the total_graphs because thats the number of subgraphs with a leaf with the wrong colour

// Perhaps overflow in the DP states it affecting it
// not using modulo operator correctly
#include <bits/stdc++.h>
#define int long long
using namespace std;
const int INF = 0x3f3f3f3f;
const int MN = 3e5 + 5;
const int MOD = 1e9 + 7;

// Visisted array, and at colour[i] the ith node is blue if colour[i] == true, otherwise it's red
bool vis[MN], colour[MN];
char temp; // used to get the input of the R/B for setup
vector<int> adj[MN]; // adjaceny list
// total_graphs: number of subgraphs containing i as the root that are valid
// rootRed/rootBlue: my DP state. at rootRed[i] there are i possible vaild subgraphs that have a root of i in the subtree i.
int n, total_graphs = 0, rootRed[MN], rootBlue[MN];
int rd = 0, bl = 0; // debugging red and blue separately

// dfs v3 because existence is pain
// suspiciously simple. . .
void insanity(int node) {
    if (vis[node] == true) return;
    vis[node] = true;
    rootRed[node] = 1; rootBlue[node] = 1;
    int sub = 0;
    for (auto next_node: adj[node]) {
        if (vis[next_node] == true) continue;
        insanity(next_node); // dfs to children
        vis[next_node] = true;

        rootRed[node] *= rootRed[next_node] + 1;
        rootBlue[node] *= rootBlue[next_node] + 1;

        rootRed[node] %= MOD; // don't want it to be 0
        rootBlue[node] %= MOD;

        if (colour[node]) sub += rootRed[next_node]; // It's blue so subtract the red,
        else sub += rootBlue[next_node]; // Same thing but opposite
    }
    if (colour[node]) rootRed[node]--; // subtract 1 if it's
    else rootBlue[node]--;

    // Reduction to not overflow
    rootRed[node] %= MOD; // don't want it to be 0
    rootBlue[node] %= MOD;
    sub %= MOD;
    total_graphs += rootRed[node] + rootBlue[node] - sub;
    total_graphs %= MOD;



    // dbg
    rd += rootRed[node]; bl += rootBlue[node];
    if (colour[node]) rd -= sub;
    else bl -= sub;
}

int32_t main () {
    cin.sync_with_stdio(0); cin.tie(0);
    int a, b;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> temp;
        if (temp == 'R') colour[i] = false;
        else colour[i] = true;
    }
    for (int i = 0; i < n - 1; i++) {
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    // dfs(1);
    insanity(1);

    if (total_graphs < 0) total_graphs = MOD + total_graphs; // Didn't do this right
    cout << total_graphs % MOD << "\n";
    // for (int i = 1; i <= n; i++) {
    //     if (colour[i]) cout << "node " << i << " colour: BLUE, Red: " << rootRed[i] << " Blue: " << rootBlue[i] << endl;
    //     else cout << "node " << i << " colour: RED,  Red: " << rootRed[i] << " Blue: " << rootBlue[i] << endl;
    // }
    // cout << "Total Red: " << rd << " Blue: " << bl << endl;

    return 0;
}

// ====================
//          1B
//        / | \
//       2B 3R 6B
//      /
//     5R
//     |
//     4R
// ====================


// problem with the top
// doesn't account for 2 red connections
// need something for the end for (!colour[1])
// right now 1 + 1 + 2 = 4 but there is supposed to be 6
// red at the top is 5

// ====================
//          1B
//        / | \
//       2R 3R 6B
//      /
//     5R
//     |
//     4R
// ====================
// Blue should be 3
// Red should be 10
// Red will be tot 7 but at the top node 1 it will have a value of 13

// total of the opposite colour of the root += 2 << (#nodes - 2), only if #nodes > 1.
// Why? because of the following . . . I see a pattern

// This needs to be apply to every opp node
// It needs to add partially total because of this
// ====================
//          4R
//          |
//          1B 3
//       1/   \ 1
//       2R    3R
// ====================
// Total for red right now would be 6, but I need to make it 7
// Blue is 1 and fine.
// Same addition?

// ====================
//          4R  6
//          |
//          1B 5
//       1/   \2    1
//       2R    3R - 5R
// ====================
// Red Expected: 12
// Red True: 10

// It's missing nodes - 1 ?

// ====================
//          4R  6
//          |
//          1B 5
//       1/ | \2    1
//       2R 6R 3R - 5R
// ====================
// Red Expected: 12
// Red True: 10


// ====================
//          1B
//        /   \
//       2R    3R
// ====================
// Blue: 1
// Red: 3
// True Red: 2
// Top Red: 3
// Difference: 3 -> 1

// ====================
//          1B
//        /   \
//       2R    3R
//      /
//     4R
// ====================
// Blue: 1
// Red: 6
// True Red: 4
// Top Red: 5
// Difference: 5 -> 2

// ====================
//          1B
//        /   \
//       2R    3R
//      /       \
//     4R       5R
// ====================
// Blue: 1
// Red: 10
// True Red: 6
// Top Red: 8
// Difference: 9 -> 4

// ====================
//          1B
//        /   \
//       2R    3R
//      /  \    \
//     4R   6R   5R
// ====================
// Blue: 1
// Red: 17
// True Red: 9
// Top Red: 14
// Difference: 15 -> 8

// ====================
//           1B
//        /  |  \
//       2R  7R  3R
//      /    |    \
//     4R    6R    5R
// ====================
// Blue: 1
// Red: 25
// True Red: 9
// Top Red: 26
// Difference: 26 -> 16
// Always a difference of a power of 2. ..
/*
7
BRRRRRR
1 2
2 3
1 4
4 5
1 6
6 7

*/
// ====================
//          1B
//        / | \
//       2B 3R 6B
//      /       \
//     5R       7R   <- (1 + 1)(1 + 1) = 4
//     |       /  \
//     4R     8R  9R
// ====================
// R - R - X18- R4 - R1
// 1   2   |   |
//         R   R
//         1   1
/*
9
BBRRRBRRR
1 2
1 3
1 6
2 5
5 4
6 7
7 8
8 9

*/
// Blue should be 6
// red should be 28? mabye 32 idk
// true red is 10
// Red at the top will be  23
