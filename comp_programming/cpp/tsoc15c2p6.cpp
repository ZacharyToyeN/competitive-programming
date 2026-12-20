// https://dmoj.ca/problem/tsoc15c2p6
// ... wow
#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MOVES[4][2] = {{0,1},{0,-1},{1,0},{-1,0}};
const int MN = 1 << 20;
const int MOD = 1e9+7;

int arr[MN];
int st[MN*2], lazy[MN*2];

void pushDown(int idx) {
    // cout << "pushDown " << idx << endl;
    st[idx*2] += lazy[idx];
    st[idx*2+1] += lazy[idx];
    lazy[idx*2] += lazy[idx];
    lazy[idx*2+1] += lazy[idx];
    lazy[idx] = 0;
}

int update(int idx, int segL, int segR, int l, int r, int val) {
    // cout << "idx " << idx << " segL " << segL << " segR " << segR << " l " << l << " r " << r << endl;
    if(segL >= r || segR <= l) return st[idx]; // outside, return val
    if(segL >= l && r >= segR) {
        lazy[idx] += val;
        st[idx] += val;
        // cout << "found at " << segL << ", " << segR << " now " << st[idx] << endl;
        return st[idx];
    }
    if(segL+1 == segR) return st[idx];
    int mid = (segL + segR) / 2;
    pushDown(idx);
    // cout << "mid " << mid << endl;
    st[idx] = min(update(idx*2, segL, mid, l, r, val), update(idx*2+1, mid, segR, l, r, val));
    st[idx] = max(st[idx], 0); // overflow watch
    return st[idx];
}

int qry(int idx, int segL, int segR, int l, int r) {
    // cout << "idx " << idx << " segL " << segL << " segR " << segR << " l " << l << " r " << r << endl;
    if(segL >= l && r <= segR) return st[idx]; // inside
    if(segL >= r || segR <= l) return INF; // outside
    if(segL+1 == segR) return INF;
    int mid = (segL+segR)/2;
    pushDown(idx);
    return min(qry(idx*2, segL, mid, l, r), qry(idx*2+1, mid, segR, l, r));
}

int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, Q;
    cin >> N >> Q;
    int sz = ceil(log2(N+1)); // bottom block size
    for(int i = 0; i < MN*2; i++) st[i] = INF;
    for(int i = 0; i < N; i++) cin >> st[(int)(pow(2, sz)+i)];
    for(int i = (int)pow(2, sz)-1; i >= 1; i--) st[i] = min(st[i*2], st[i*2+1]); // build

    for(int i = 0; i < Q; i++) {
        // cout << "at " << i << " and " << Q << endl;
        int a, b, c;
        cin >> a >> b >> c;
        update(1, 0, pow(2, sz), a-1, b, -1*c);
        cout << max(qry(1, 0, pow(2, sz), a-1, b),0) << " " << max(qry(1, 0, pow(2, sz), 0, N),0) << "\n";
        // cout << "N " << sz << endl;for(int i = 0; i < pow(2, sz+1); i++) {cout << st[i] << " ";}
    }
    return 0;
}
// You need to just AC more
