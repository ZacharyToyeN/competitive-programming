// https://codeforces.com/contest/2295/problem/E
// evil ahh requires cord compression?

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
const int MN = 1002;
const int MOD = 1e9 + 7;

int dp[MN][MN], p[MN][MN];
int holds[200007][2];
int ex[400007];
int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int n, T;
    cin >> T;
    for(int t = 0; t < T; t++) {
        unordered_map<int, int> cc;
        cin >> n;
        int ctr = 0;
        for(int i =0; i < n; i++) {
            int a, b;
            cin >> a >> b;
            holds[i][0] = a;
            holds[i][1] = b;
            ex[i*2]=a;
            ex[i*2+1]=b;
        }
        sort(ex, ex+2*n);
        for(int i = 0; i < n*2; i++) {
            if(!cc.contains(ex[i])) {
                cc.insert({ex[i], ctr});
                ctr++;
            }
        }
        for(int i = 0; i <= ctr+1; i++) {
            for(int j = 0; j <= ctr+1; j++) {
                p[i][j] = 0;
                dp[i][j] = 0;
            }
        }
        for(int i = 0; i < n; i++) {
            p[cc.find(holds[i][0])->second][cc.find(holds[i][1])->second] += 1;
            // cout << "adding to " << cc.find(holds[i][0])->second << ", " << cc.find(holds[i][1])->second << endl;
        }
        
        int b = 0;
        for(int i = ctr; i >= 0; i--) {
            for(int j = ctr; j >= 0; j--) {
                dp[i][j] = max(dp[i+1][j], dp[i][j+1]) + p[i][j];
                // if(b < dp[i][j]) cout <<"beat " << i << ", " << j << endl;
                b = max(b, dp[i][j]);
            }
        }
        cout << b << endl;
    }

    return 0;
}
// You need to just AC more