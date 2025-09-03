// https://dmoj.ca/problem/yac7p4

// dijkstra's?
// only every time 2 paparazzo are in 1 town at the same time, they can be treated as 1
// O(N^3) to run dijkstras out from the town he is in to get a distance map, then move ever paparazzo using the distance map

// this probably wont work

// Wait tree hanging or something like that, you can update the distance of each node to the new root (place where Nils is)
// but how?///

// So choose a root first
// then have every node point towards the node that makes it go closer to the root
// Then you can reroot by updating it's adj nodes to point towards it, then for all nodes not already pointing at it, add them to the qu
// so in the end all nodes point/lead to the new root.
// then to update, for every paparazzo town, move them to the town there town is pointing at.

// didn't reset pap
#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 2e5 + 7;

vector<int> adj[MN];
int pointer[MN];
bool vis[MN];
int pap[MN]; // if a paparazzo is there or not
int nextpap[MN];

void point(int root) {
    queue<int> qu;
    qu.push(root);
    vis[root] = true;
    while(!qu.empty()) {
        int node = qu.front();
        qu.pop();
        for (int next: adj[node]) {
            if (vis[next] == true) continue;
            vis[next] = true;
            if (pointer[next] == node) continue;
            pointer[next] = node;
            qu.push(next);
        }
    }
}

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, M;
    cin >> N >> M;
    for (int i = 1; i < N; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].pb(b);
        adj[b].pb(a);
    }
    for (int i = 1; i <= N; i++) pap[i] = 1;

    for (int m = 0; m < M; m++) {
        for (int i = 1; i <= N; i++) vis[i] = false;
        int town;
        cin >> town;
        point(town); // re rout to main town
        pointer[town] = town;
        // for (int i  = 1; i <= N; i++) {
        //     cout << "pap " << i << " to " << pap[i] << endl;
        // } 

        for (int i = 1; i <= N; i++) { // for each town
            if(pap[i] == 0) continue;
            nextpap[pointer[i]]++; // move the pap
        }
        int ans = 0;
        for (int i = 1; i <= N; i++) {
            pap[i] = 0;
            if (nextpap[i]) {
                pap[i]++;
                ans++;
            }
            nextpap[i] = 0;
        }
        cout << ans << endl;
    }
    return 0;
}
// You need to just AC more (this is now free motivation)


/*
6 4
1 2
2 3
3 4
4 5
5 6
3
1
2
1

4 - at 2, 3, 4, 5
4 - at 1, 2, 3, 4
2 - at 2, 3
2 - at 1, 2


*/