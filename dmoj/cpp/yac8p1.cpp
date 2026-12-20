// https://dmoj.ca/problem/yac8p1
// sorts should never overlap?
// This should be right^ (previously failed)

#include <bits/stdc++.h>
#define ll long long
#define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 1e6 + 6;

int a[MN];
int bad[MN];

int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N;
    cin >> N;
    for(int i = 0; i < N; i++) {
        cin >> a[i];
        a[i]--;
    }
    for(int i = 0; i < N; i++) {
        int multi = 1;
        if(a[i] != i) {
            if(a[i] > i) {
                bad[i]++;
                bad[a[i]+1]--;
            }
            else {
                bad[a[i]]++;
                bad[i+1]--;
            }
        }
    }
    int tot = 0, diff = 0;
    for(int i = 0; i < N; i++) {
        diff += bad[i];
        if(diff != 0) tot++;
    }
    cout << tot << endl;
    return 0;
}
// You need to just AC more