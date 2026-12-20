// https://dmoj.ca/problem/cco09p3
// Don't google geoducks, you disappear instantly
// time to overcomplicate it :)

// I should make my own template
#include <bits/stdc++.h>
#define ll long long
#define mp make_pair
#define pqpi priority_queue<pair<int, int>
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 1000 + 5;

vector<pair<int, int>> adj[101];
int stan[MN], mario[MN], ducks[MN];
int distStan[MN], distMario[MN];

int main () {
    cin.sync_with_stdio(0); cin.tie(0);
    int V, E, S, M, G, t;
    int a, b, l;
    cin >> V >> E >> S >> M >> G >> t;
    for (int i = 0; i < E; i++) {
        cin >> a >> b >> l;
        adj[a].push_back(mp(b, l));
        adj[b].push_back(mp(a, l));
    }
    for(int i = 0; i < S; i++) {
        cin >> a; 
        stan[i] = a;
    }
    for(int i = 0; i < M; i++) {
        cin >> a;
        mario[i] = a;
    }
    for(int i = 0; i < G; i++) {
        cin >> a;
        ducks[i] = a;
    }
    // Input is so long :(
    int stan_idx = 0, mario_idx = 0;
    int stan_dist =
    while (t) { // while there is time left

    }


    return 0;
}