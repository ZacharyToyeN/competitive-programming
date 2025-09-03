// https://dmoj.ca/problem/yac8p2

// theory: it might be find 2 values that xor together to = X
// ok binary search then because linear search optimizes to bin search

// Idk why this fails
#include <bits/stdc++.h>
#define ll long long
// #define int long long 
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 1e6+6;
int N, X;
int paint[MN];


int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    cin >> N >> X;
    for(int i = 0; i < N; i++) cin >> paint[i];
    sort(paint, paint + N);
    bool good = false;
    for(int i = 0; i < N; i++) {
        int checkVal = lower_bound(paint, paint + N, (paint[i] ^ X)) - paint;
        // cout << i << " " << checkVal << " found "<< (paint[i] ^ X)<< endl;
        if(checkVal == i || checkVal == N) continue;
        if((paint[checkVal] ^ paint[i]) == X) {
            good = true;
            break;
        }
        if(good) break;
    }
    if(good) cout << "YES" << endl;
    else cout << "NO" << endl;

    return 0;
}
// You need to just AC more (this is now free motivation)

/*
10 192
235 43 2 2 7 20 4 2 4 14

10 192
235 42 2 2 7 20 4 2 4 14

*/