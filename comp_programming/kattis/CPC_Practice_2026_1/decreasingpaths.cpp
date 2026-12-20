// https://open.kattis.com/contests/eeqpbg/problems/decreasingpaths

// dijsktra but start at every local min?

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MOVES[8][2] = {{0,1},{0,-1},{1,0},{-1,0},{1,1},{1,-1},{-1,1},{-1,-1}};
const int MN = 267;
const int MOD = 1e9 + 7;

int arr[MN][MN];
int dis[MN][MN];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int r, c;
    cin >> r >> c;
    for(int i = 0; i < r; i++) {
        for(int j = 0; j < c; j++) cin >> arr[i][j];
    }
    queue<pair<int, int>> q;

    for(int i = 0; i < r; i++) {
        for(int j = 0; j < c; j++) {
            bool g = true;
            for(auto [x, y]: MOVES) {
                if(i+x < 0 || y+j < 0 || x+i >= r || y+j >= c) continue;
                if(arr[i+x][y+j] < arr[i][j]) g = false;
            }
            if(g) {
                q.push({i, j});
                dis[i][j] = 1;
            }
        }
    }
    // cout << "what" << endl;

    while(!q.empty()) {
        auto [x, y] = q.front();
        q.pop();
        // cout << x <<  " " << y << " " << q.size() << endl;
        for(auto [x2, y2]: MOVES) {
            if(x+x2 < 0 || y+y2 < 0 || x+x2 >= r || y+y2 >= c) continue;
            if(dis[x+x2][y+y2] >= dis[x][y] + 1) continue;
            if(arr[x][y] >= arr[x+x2][y+y2]) continue;
            dis[x+x2][y+y2] = dis[x][y] + 1;
            // cout << "to " << x+x2 << " " << y+y2 << " from " << x << " " << y << endl;
            q.push({x+x2, y+y2});
        }
    }
    int b = 0;
    for(int i = 0; i < r; i++) {
        for(int j = 0; j < c; j++) {
            b = max(b, dis[i][j]);
        }
    }
    cout << b << endl;

    return 0;
}
// You need to just AC more