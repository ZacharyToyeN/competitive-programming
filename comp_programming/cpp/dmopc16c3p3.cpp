// https://dmoj.ca/problem/dmopc16c3p3

// wait, N max of 5000 so N^2 works ?

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 5000 + 5;

// ok i think i know what to do (not i dont)
// for every ghost you kill it or not, so dp[i][j] storing a pair<int, int> with <kills, magic>
// i for up to the ith ghost
// Always kill a ghost if s - m > 0, if possible (THIS IS IMPORTANT as it's ALWAYS optimal)
// so with 1 ghost kill it if possible
// 2 ghosts, kill first, then kill second if enough magic
// or leave first, kill second.
// or leave both
// For the third ghost the most optimal is

// // Idea: (seems to simple for 10p so I'm guessing I'm wrong)
// // I think I got it, at dp[i] the max possible <kills, magic> is stored when accounting for up to the ith ghost
// // to calculate dp[i], check from dp[0] to dp[i-1] (N^2 time) for it's kills and magic and if you can do better by killing
// // the ith ghost if possible, then update?


// Idea:
// I think I got it, at dp[i] the max possible <kills, magic> is stored when accounting for up to the ith ghost
// to calculate dp[i], check from dp[0] to dp[i-1] (N^2 time) for it's kills and magic and if you can do better by killing
// the ith ghost if possible, then update?

// wtf what I thinking about back then?

// cost, return
pair<int, int> ghosts[MN];
// ith ghost, take or not
pair<int, int> dp[MN];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, M;
    cin >> N >> M;
    for(int i = 0; i < N; i++) cin >> ghosts[i].first >> ghosts[i].second;
    dp[0].second = M;
    dp[0].first = M;
    if(dp[0].first >= ghosts[0].first) dp[0].first = M-ghosts[0].first + ghosts[0].second;
    for(int i = 1; i < N; i++) {
        dp[i].second = max(dp[i-1].first, dp[i-1].second);
        dp[i].first = max(dp[i].second, dp[i].second-ghosts[0].first + ghosts[0].second);
    }
    cout << max(dp[N-1].first, dp[N-1].second) << endl;
    return 0;
}
// You need to just AC more (this is now free motivation)



// // cost, return
// pair<int, int> ghosts[MN];
// // kills, magic
// pair<int, int> dp[MN];

// int main() {
//     cin.sync_with_stdio(0); cin.tie(0);
//     int N, M;
//     cin >> N >> M;
//     for (int i = 0; i < N; i++) {
//         cin >> ghosts[i].first >> ghosts[i].second;
//     }
//     dp[0] = mp(0, M);
//     for (int i = 1; i < MN; i++) {
//         int mKill = 0, mMagic = M; // base
//         for (int j = 0; j < i; j++) {
//             int k = dp[j].first, m = dp[j].second;
//             if (m > ghosts[j].first) {
//                 k++;
//                 m += ghosts[j].second - ghosts[j].first;
//             }
//             // more kills, or same kills and more magic.
//             if (k >  mKill || (k == mKill && m > mMagic)) {
//                 mKill = k;
//                 mMagic = m;
//             }
//         }
//         dp[i] = mp(mKill, mMagic);
//     }
//     for (int i=0; i<N; i++) cout << "At " << i << " " << dp[i].first << " " << dp[i].second << endl;
//     cout << dp[N].first << " " << dp[N].second << endl;
//     return 0;
// }
// You need to just AC more (this is now free motivation)