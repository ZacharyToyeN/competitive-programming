// https://dmoj.ca/problem/ac19p4
// Obersvations:
// Points must make a cycle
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
const int MN = 2e3 + 3;
const int MOD = 1e9 + 7;

struct item {
    int a;
    int b;
    int c;
    int d;

    bool operator<(const struct S& other) const {
        return a < other.a;
    }
};

pair<int, int> arr[MN];
vector<pair<int, int>> adj[MN];
bool vis[MN];
int brute(int start) {
    for(int i = 0; i < MN; i++) vis[i] = false;
    int best = -1;
    priority_queue<vector<item>> pq;
    pq.push_back(item(0, start, -INF, -INF));
    vis[start] = true;
    while(!pq.empty()) {
        item temp = pq.top();
        int count = temp.a;
        int place = temp.b;
        int x = temp.c;
        int y = temp.d;

        pq.pop();
        for(auto next: adj[place]) {
            if(vis[next]) continue;
            if(next == start) continue;
            vis[next] = true;
            if(count == 3) {
                best = max(best, abs(arr[start].first * x) * abs(arr[start].second * y));
            }
            if(count == 1) pq.push_back(item(count+1, place, arr[next].first, arr[next].second));
            else pq.push_back(item(count+1, place, -INF, -INF));
        }
    }
    return best;
}

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, ans = -1;
    cin >> N;
    for(int i = 0; i < N; i++) {
        int a, b;
        cin >> a >> b;
        arr[i] = {a, b};
        adj[a].push_back(i);
    }

    for(int i = 0; i < N; i++) {
        ans = max(ans, brute(i));
    }
    cout << ans << endl;


    // Cycle detection for 4???



    return 0;
}
// You need to just AC more

