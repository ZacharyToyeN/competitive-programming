// https://open.kattis.com/contests/mzff6r/problems/mallmania
// BFS Implementation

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
const int MN = 2005;
const int MOD = 1e9 + 7;

int vis[MN][MN];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int n1, n2, a, b;
    while (1) {
        for(int i = 0; i < MN; i++) {
            for(int j = 0; j < MN; j++) {
                vis[i][j] = INF;
            }
        }

        cin >> n1;
        if(!n1) break;
        for(int i = 0; i < n1; i++) {
            cin >> a >> b;
            vis[a][b] = -1;
        }
        queue<pair<int, int>> qu;

        cin >> n2;
        for(int i = 0; i < n2; i++) {
            cin >> a >> b;
            qu.push({a, b});
            vis[a][b] = 0;
        }
        int ans = 0;
        while(!qu.empty()) {
            auto [a, b] = qu.front();
            // cout << a << " " << b << endl;
            qu.pop();
            for(auto [dx, dy]: MOVES) {
                if (!(a+dx >= 0 && b+dy >= 0 && a+dx <= 2000 && b+dy <= 2000)) continue;
                if(vis[a+dx][b+dy] == -1) {
                    ans = vis[a][b] + 1;
                    break;
                }
                if(vis[a+dx][b+dy] <= vis[a][b]+1) continue;
                vis[a+dx][b+dy] = vis[a][b]+1;
                qu.push({a+dx,b+dy});
            }
            if(ans) break;
        }
        cout << ans << endl;
    }

    return 0;
}
// You need to just AC more