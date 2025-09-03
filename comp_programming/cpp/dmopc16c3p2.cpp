// https://dmoj.ca/problem/dmopc16c3p2

// this seems too simple but I think it should work
// At the time a jack is taken out, it will never be broken into more pieces than jacks taken out before it, also jack are never removed
// so it should be possible to just work backwards

#include <bits/stdc++.h>
#define ll long long
#define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 1e5 + 5;

int splits[MN], ans[MN];

int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, K, D;
    cin >> N >> K >> D;
    for (int i = 1; i <= N; i++) {
        char qType;
        cin >> qType;
        if(qType == 'T') {
            splits[i] = -1;
        }
        else if (qType == 'B') {
            cin >> splits[i];
        }
    }
    // Backwards
    int pieces = 1;
    for(int i = N; i > 0; i--) {
        if(splits[i] > 0 && pieces < D) pieces *= splits[i]; // no overflow
        else ans[i] = pieces;
        if(pieces >= D) ans[i] = -1;
    }

    for (int i = 1; i <= N; i++) {
        if(splits[i] != -1) continue;
        if(ans[i] == -1) cout << "dust" << endl;
        else cout << ans[i] << endl;
    }

    return 0;
}
// You need to just AC more (this is now free motivation)