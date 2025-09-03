// https://dmoj.ca/problem/tcc1p2
// Practice for the ccc, no outside code

// data structure?
#include <bits/stdc++.h>
#define int long long
using namespace std;
const int MN = 1e6 +6;

// 1-indexed pref
int pref[MN], arr[MN];
// index, increased amount
vector<pair<int, int>> loc[MN] = {};
int back[MN];

int32_t main() {
    cin.sync_with_stdio(0);
    cin.tie(0);

    int N, K, total = 0;
    cin >> N >> K;
    for(int i = 0; i < N; i++) {
        cin >> arr[i];
        total += arr[i];
    }
    for(int i = 1; i <= K; i++) cin >> back[i];

    for(int i = 1; i <= N; i++) pref[i] = pref[i-1] + arr[i-1];
    for(int i = 0; i < N; i++) {
        int a = arr[i];
        if(a <= K) loc[a].push_back({i+1, max(i - back[a], (int)0)});
    }

    for(int i = 1; i <= K; i++) {
        int ans = total;
        int b = back[i];
        for(int j = loc[i].size()-1; j >= 1; j--) {
            // cout << loc[i][j].first << " " << loc[i][j].second << endl;
            // cout << loc[i][j].first << " - " <<  b << " - "<< loc[i][j].second << " < " << loc[i][j-1].first << endl;
            if(loc[i][j].second < loc[i][j-1].first) {
                loc[i][j-1].second = max(loc[i][j-1].second - abs(loc[i][j-1].first - loc[i][j].second), (int)0);
                loc[i][j].second =  loc[i][j-1].first;
            }
        }

        for(auto [l,r]: loc[i]) {
            // cout << "l " << l << " r " << r << endl;
            // cout << i << ": " << (pref[l] - pref[max(l-b, (int)0)]) << endl;
            ans -= (pref[l] - pref[r]);
        }
        cout << ans << endl;
    }



    return 0;
}