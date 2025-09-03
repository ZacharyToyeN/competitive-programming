// https://dmoj.ca/problem/dmopc15c2p3
// what kind of scissors can cut through 10^18 pieces of paper AT ONCE?
// odd numbers making this harder >:(

// nvm you can just pick up leftover paper
// cut up, doubling until cutSize * 2 > K
// then check for enough pieces
// then just divide by k
#include <bits/stdc++.h>
#define ll long long
#define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 1e18 + 3;

int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, K, ans = 0, pieces = 1, cutSize = 1;
    cin >> N >> K;
    while (K >= cutSize * 2 && N >= pieces + cutSize) {
        pieces += cutSize;
        cutSize *= 2;
        ans++;
    }
    if (N <= pieces) cout << ans;
    else {
        // then cut at cutSize
        pieces += cutSize;
        cutSize = K;
        ans++;
        // then cut at max
        int halfAns = (N - pieces) / (cutSize) + 1; // round up
        if ((N - pieces) % (cutSize) == 0) halfAns--; // unless int number
        cout << halfAns + ans << endl;
    }

    return 0;
}
// You need to just AC more (this is now free motivation)