// Practice for the ccc, no outside code

// sub2 attempt
// math is hard

#include <bits/stdc++.h>
#define int long long
using namespace std;
const int MN = 1e6 + 6;
const int MOD = 1e9 + 7;

// hope this works 1e9/2 times
int modder(int n) {
    int a = 1;
    for(int i = 0; i < n; i++) {
        a *= 2;
        a %= MOD;
    }
    return a;
}

int32_t main() {
    cin.sync_with_stdio(0);
    cin.tie(0);

    int M, K;
    int a, b;
    cin >> M >> K;
    for(int i = 0; i < K; i++) {
        cin >> a >> b;
    }

    if(K == 0 || M % 2 == 0) {
        if(M % 2 == 0) cout << M/2*3 << endl << modder(M/2);
        else cout << (M+1)/2*3 << endl << ((M+1)/2*((modder(M/2))%MOD))%MOD << endl;
        return 0;
    }
    // left right edge or top bottom edge
    if((b == 1 || b == M) || a != 2) {
        cout << (M+1)/2*3 << endl << ((M+1)/2*((modder(M/2))%MOD))%MOD << endl;
        return 0;
    }

    // middle
    // 2 squares overlapping on a corner
    cout << 4 + (M-3)/2*3 << endl;
    cout << modder((M-3)/2) << endl;


    return 0;
}