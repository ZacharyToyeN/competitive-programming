// https://dmoj.ca/problem/ccc12s5
// Why is this just much simpler than s5 for ccc04
// I need to visualize the dp

// 0-based indexing
// dp state: dp[i][j] contains the number of ways to get to (i,j)
// dp transition: dp[i][j] = dp[i-1][j] + dp[i][j-1]
// base case: dp[0][0] = 1

#include <bits/stdc++.h>
using namespace std;

const int MN = 25;

// For cage, 0s are traversable and 1s are blocked
int dp[MN][MN], cage[MN][MN];

int main() {
    int R, C, K;
    cin >> R >> C >> K;
    for(int i = 0; i < K; i++) {
        int a, b;
        cin >> a >> b;
        cage[a-1][b-1] = 1;
    }
    dp[0][0] = 1;
    for(int i = 0; i < R; i++) {
        for(int j = 0; j < C; j++) {
            if(cage[i][j] == 1) continue;
            if(i != 0) dp[i][j] += dp[i-1][j];
            if(j != 0) dp[i][j] += dp[i][j-1];
        }
    }
    cout << dp[R-1][C-1] << endl;


}
// You need to just AC more