// https://dmoj.ca/problem/dpk
// And that's just a theory, a game theory
// no way it's just https://www.youtube.com/watch?v=qMFpOcLroOg&ab_channel=TED-Ed
// I was remembering this during the game theory meeting. . .
#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 1e5 + 5;
int dp[MN], pos_moves[105]; // dp[i] where i is 1 for winning and 0 for losing
int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, K;
    cin >> N >> K;
    for (int i = 0; i < N; i++) cin >> pos_moves[i];
    for (int i = 0; i <= K; i++ ){
        // cout << "cur on " << i << endl;
        for (int j = 0; j < N; j++) {
            if (i - pos_moves[j] < 0) continue;
            // cout << "dp[" << i - pos_moves[j] << "]: " << dp[i - pos_moves[j]] << endl;
            if (dp[i - pos_moves[j]] == 0) dp[i] = 1; // If you can move your oppentent to a losing state, it's a winning state
            // Else leave it at a losing state
        }
    }
    if (dp[K] == 1) cout << "First\n"; // if you start on a winning state you win.
    else cout << "Second\n";
    // for (int i = 0; i <= K; i++) cout << dp[i] << " ";
    return 0;
}