// attempt for sub1
// find the left most and right most that are wrong

#include <bits/stdc++.h>
#define ll long long
#define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 1e6+6;

int a[MN];

int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N;
    cin >> N;
    for(int i = 0; i < N; i++) {
        cin >> a[i];
        a[i]--;
    }
    int l = -1;
    int r = -1;
    for(int i = 0; i < N; i++) {
        if(a[i] != i) {
            l = i;
            break;
        }
    }
    for(int i = N-1; i >= 0; i--) {
        if(a[i] != i) {
            r = i;
            break;
        }
    }
    if(l == -1 || r == -1) cout << 0 << endl;
    else cout << r - l + 1 << endl;

    return 0;
}
// You need to just AC more
/*
6
3 1 2 4 5 6

6
2 6 5 4 3 1

*/