// https://dmoj.ca/problem/ccc07j5
// You need to just AC more (this is now free motivation)

// let's not be lazy anymore
// this idiot forgot to cin >> N;
#include <bits/stdc++.h>
#include <vector>
using namespace std;
#define int long long

vector<int> motel = {0, 990, 1010, 1970, 2030, 2940, 3060, 3930, 4060, 4970, 5030, 5990, 6010, 7000};
int dp[20+14+4]; // max added stops + base + space
int32_t main() {
    int minDist, maxDist, N;
    cin >> minDist >> maxDist >> N;
    for(int i = 0; i < N; i++) {
        int a;
        cin >> a;
        motel.push_back(a);
    }
    sort(motel.begin(), motel.end());
    dp[0] = 1;
    for(int i = 0; i < motel.size(); i++) {
        // binary search for mindist away and max dist away? if values were larger
        for(int j = 0; j < i; j++) {
            if(motel[i] - motel[j] > maxDist) continue;
            if(motel[i] - motel[j] < minDist) break;
            dp[i] += dp[j];
        }
    }
    cout << dp[N+14-1] << endl;


    return 0;
}