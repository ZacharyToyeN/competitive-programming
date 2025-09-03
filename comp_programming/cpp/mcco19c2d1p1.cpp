// https://dmoj.ca/problem/mcco19c2d1p1
// Start: 1:05pm
// working backwards with dsu
// Time Complexity is O(K𝞪(N)) where 𝞪 is the ackermann function????

// increase mn to not segfault

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;

const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = (2e5 + 4) * 2;

int dsu[MN], queries[MN], answers[MN];
bool invalid[MN];
int heads = MN;
vector<int> adj[MN];

int find(int a) {
    if(dsu[a] < 0) return a;
    dsu[a] = find(dsu[a]); // Path compression
    return dsu[a];
}

void merge(int a, int b) {
    a = find(a);
    b = find(b);
    if(a == b) return;
    if(dsu[a] > dsu[b]) swap(a, b); // Merge by small to large
    // cout << "Connected " << a << " " << b << endl;
    dsu[a] += dsu[b];
    dsu[b] = a;
    heads--; // a head was removed
    // cout << "heads " << heads << endl;
}


int main() {
    cin.sync_with_stdio(0);
    cin.tie(0);
    memset(dsu, -1, sizeof(dsu));
    int N, M, K;
    cin >> N >> M;
    for(int i = 0; i < M; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].pb(b);
        adj[b].pb(a);
    }
    cin >> K;
    heads = N - K;
    for(int i = 0; i < K; i++) {
        cin >> queries[i];
        invalid[queries[i]] = true;
    }

    for(int i = 0; i < N; i++) {
        if(invalid[i]) continue;
        // cout << "valid " << i << endl;
        for(auto next: adj[i]) {
            if(!invalid[next]) merge(next, i);
        }
    }

    for(int i = K-1; i >= 0; i--) { // Working backwards
        // cout << "Query " << i << " adds " << queries[i] << endl;
        answers[i] = heads;
        invalid[queries[i]] = false; // the queried node is now valid
        heads++; // this adds a new head
        for(auto next: adj[queries[i]]) {
            if(!invalid[next]) merge(next, queries[i]);
        }
    }

    cout << heads << endl;
    for(int i = 0; i < K; i++) {
        cout << answers[i] << endl;
    }

    return 0;
}
// You need to just AC more

/*
11 13
0 1
0 2
0 3
0 4
0 5
1 5
1 6
2 8
4 7
5 9
7 8
7 10
8 9
7
7
2
5
10
9
0
6


Leave 1 3 4 8
works fine . . .
*/