// https://dmoj.ca/problem/dpe
// knapsack 0 - 1

// oh there limitations on value are much lower so it's dp on that?

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 1e5+5;

dp[101][MN]; // lowest weight for value i with the first N items ?
pair<int, int> items[101]; // weight, val

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, W;
    cin >> N >> W;
    for (int i = 1; i <= N; i++) cin >> items[i].first >> items[i].second;
    sort(items, items+N);

    for(int i = items[].first; i <= MN; i++) dp[1][i]

    for(int i = 1; i <= N; i++) { // first i items
        for(int j = 1; j <= MN; j++) { // up to weight j
            // dp[i][j] is the max value with a max weight of j
            dp[i][j] = dp[i - 1][j]; // base
            dp[i][j] = dp[i - 1][j - items[j].second] + items[j].first; 
        }
    }
    int best = 0;
    for(auto [w, v]: dp[N]) best = max(best, v);

    cout << best << endl;

    return 0;
}
// You need to just AC more (this is now free motivation)
