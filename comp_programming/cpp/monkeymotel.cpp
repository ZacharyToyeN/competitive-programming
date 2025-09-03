// https://dmoj.ca/problem/monkeymotel
// Small to large merge template (so I thought)
// O(N^2) if not more, probably way to slow 2.5e8 ?

// Run small to large merging to find the cost of each node and insert the cost, node and subtree size into a vector
// Sort the vector based on cost, then subTree size, then node number.
// then use lowerbound search on the vector to answer the queries

#include <bits/stdc++.h>
#define ll long long
// #define int long long 
#define endl "\n"
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 3e5 + 5;

int sizes[MN], subTree[MN]; // room size, size of the subtree
vector<int> adj[MN]; // adj list
int max_num[MN]; // value of num
set<int> housingSet[MN]; // All room sizes that are in it's subtree

// Hopefully takes care of the subtree issues
struct posAnswer {
    int cost;
    int node;
    int subTreeSize;
};
struct posAnswer new_rename (int cost, int node, int subTreeSize){
    posAnswer tempStruct;
    tempStruct.cost = cost;
    tempStruct.node = node;
    tempStruct.subTreeSize = subTreeSize;
    return tempStruct;
};
vector<posAnswer> answers; // contains all possible answers
// custom sort operation
struct less_than{
    inline bool operator() (const posAnswer& struct1, const posAnswer& struct2) {
        if (struct1.cost == struct2.cost) {
            if (struct1.subTreeSize == struct2.subTreeSize) return (struct1.node < struct2.node);
            else return (struct1.subTreeSize < struct2.subTreeSize);
        }
        else return (struct1.cost < struct2.cost);
    }
};
// Just a comparision for lower_bound
bool funny_compare(const posAnswer &struct1, const int i) {
    return struct1.cost < i;
}

// cur_cost will keep track of the cost
int dfs(int node, int parent, int cur_cost) {
    // cout << "Currently on " << node << endl;
    int highest_cost = 1;
    for (auto next: adj[node]) {
        if (next == parent) continue;
        int pot_cost = dfs(next, node, cur_cost);
        if (pot_cost > highest_cost) highest_cost = pot_cost; // track the highest cost so far
        if (housingSet[node].size() < housingSet[next].size()) swap(housingSet[node], housingSet[next]);
        housingSet[node].merge(housingSet[next]);
        subTree[node]+= subTree[next];
    }
    // Do something here
    housingSet[node].insert(sizes[node]);
    // Loop until it reachs the highest connective cost
    bool breaker = false;
    while (breaker == false) {
        breaker = true;
        for (auto i: housingSet[node]) {
            if (i == cur_cost) {
                cur_cost++;
                breaker = false;
            }
        }
    }
    max_num[node] = cur_cost;
    answers.push_back(new_rename(cur_cost, node, subTree[node]));
    return cur_cost;
}

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    for (int i = 0; i < MN; i++) subTree[i] = 1;
    int N, Q;
    cin >> N >> Q;
    for (int i = 1; i <= N; i++) cin >> sizes[i];
    for (int i = 0; i < N - 1; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    dfs(1, -1, 1);
    // Ok costs are generated now in O(N^2), time for queries
    // What about lower_bound search + sort() on a vector ? idk N(QNlogN)
    sort(answers.begin(), answers.end(), less_than()); // this is very cool
    // for (int i = 0; i < N; i++) cout << i << ": " << answers[i].cost << " " << answers[i].node << " " << answers[i].subTreeSize << endl;
    for (int i = 0; i < Q; i++) {
        int q; cin >> q;
        auto final_answer_index = lower_bound(answers.begin(), answers.end(), q, funny_compare) - answers.begin();
        struct posAnswer ans = answers[final_answer_index];
        if(ans.cost < q) cout << "-1" << endl;
        else cout << ans.node << endl;
    }
    // for (int i = 0; i < N; i++) cout << i << ": " << max_num[i] << endl;
    return 0;
}
// You need to just AC more (this is now free motivation)
// I can't AC :(

/*
8 3
2 1 1 1 1 1 2 1
1 2
2 3
3 4
3 5
3 6
6 7
7 8
5
1
3

*/

//