// https://dmoj.ca/problem/dmopc14c5p4
// ad-hoc time because I'm a failure

// Observations
// Probably has to something to do with sorting
// They can be split into 2 lists, good protection and bad protection

// Ideas
// Greedy maybe? Take from bad if bad[i] * 2 < h[j] else take from high.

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

vector<int> high, low;
int l[MN], h[MN];

int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, M;
    cin >> N >> M;
    for(int i = 0; i < N; i++) {
        int a, b;
        cin >> a >> b;
        if(b == 1) low.pb(a);
        else high.pb(a);
    }
    sort(low.begin(), low.end());
    sort(high.begin(), high.end());
    int ans = 0;
    for(int i = 1; i <= (int)low.size(); i++) l[i] = l[i-1] + low[i-1];
    for(int i = 1; i <= (int)high.size(); i++) h[i] = h[i-1] + high[i-1];

    for(int i = 0; i <= (int)high.size(); i++) {
        int w = h[i];
        if(w > M) break;
        int numL = upper_bound(l, l + low.size() + 1, M-w) - l - 1;
        ans = max(ans, i*2+numL);
    }
    cout << ans << endl;

    return 0;
}
// You need to just AC more
