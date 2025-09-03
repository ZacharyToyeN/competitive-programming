// https://dmoj.ca/problem/ioi94p1
// simple dp
// I hate pointers
#include <bits/stdc++.h>
using namespace std;

const int MN = 105;

int tri[MN][MN];
int dp[MN][MN];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N;
    cin >> N;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j <= i; j++) {
            cin >> tri[i][j];
        }
    }
    dp[0][0] = tri[0][0];
    for(int i = 1; i < N; i++) {
        for(int j = 0; j <= i; j++) {
            if(j != i) dp[i][j] = dp[i-1][j] + tri[i][j];   
            if(j != 0) dp[i][j] = max(dp[i][j], dp[i-1][j-1] + tri[i][j]);
        }
    }
    int high = 0;
    for(int i = 0; i < N; i++) if(dp[N-1][i] > high) high = dp[N-1][i];

    cout << high << endl;
    return 0;
}