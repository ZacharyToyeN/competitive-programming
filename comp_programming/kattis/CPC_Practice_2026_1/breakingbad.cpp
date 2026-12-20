// https://open.kattis.com/contests/eeqpbg/problems/breakingbad
// idea: simple bfs? bipartite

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
const int MN = 1e5+5;
const int MOD = 1e9 + 7;

map<string, int> sti;
map<int, string> its;
vector<int> adj[MN];
int vis[MN];


int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, M;
    cin >> N;
    for(int i = 0; i < N; i++) {
        string s;
        cin >> s;
        sti[s] = i;
        its[i] = s;
    }
    cin >> M;
    for(int i = 0; i < M; i++) {
        string a, b;
        cin >> a >> b;
        adj[sti[a]].push_back(sti[b]);
        adj[sti[b]].push_back(sti[a]);
    }

    queue<pair<int, int>> qu;
    int ptr = 0;
    while(ptr < N) {
        // cout << "ptr" << ptr << endl;
        if(vis[ptr] != 0) {
            ptr += 1;
            continue;
        }
        qu.push({ptr, 1});
        vis[ptr] = 1;
        while(!qu.empty()) {
            auto [n, c] = qu.front();
            qu.pop();
            // cout << " n  " << n << " " << c << endl;
            int c1 = 2;
            if(c == 2) c1 = 1;
            for(auto n1: adj[n]) {
                if(vis[n1]) continue;
                // cout << "adj " << n1 << endl;
                vis[n1] = c1;
                qu.push({n1, c1});
            }
        }
        ptr += 1;
    }
    bool imposs = false;
    for(int i = 0; i < N; i++) {
        for(auto n: adj[i]) {
            if(vis[i] == vis[n]) imposs = true;
        }
    }
    if(imposs) cout << "impossible" << endl;
    else {
        for(int i = 0; i < N; i++) {
            if(vis[i] == 1) {
                cout << its[i] << " ";
            }
        }
        cout << endl;
        for(int i = 0; i < N; i++) {
            if(vis[i] == 2) {
                cout << its[i] << " ";
            }
        }
        cout << endl;
    }



    return 0;
}
// You need to just AC more