// https://dmoj.ca/problem/dpr

// Raise the matrix to the nth power?

/*
Let a node be n
Each path coming out of n can be defined by the sum of the number of paths
that go into node n on the previous step.

Path from n, x = sum(num paths from ??, n) on the previous step.
how to matrix?
oh it was that simple. . .
*/


#include <bits/stdc++.h>

#define int long long

using namespace std;

const int MN = 50 + 4;
const int MOD = 1e9 + 7;
int ans[MN][MN], pow2[MN][MN], temp[MN][MN];

void mult(int t[MN][MN], int a[MN][MN], int b[MN][MN]) {
    for(int i = 0; i < MN; i++) {
        for(int j = 0; j < MN; j++) {
            t[i][j] = 0;
            for(int k = 0; k < MN; k++) {
                t[i][j] += a[i][k] * b[k][j];
                t[i][j] %= MOD;
            }
        }
    }
}

int32_t main() {
    int N, K;
    cin >> N >> K;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            cin >> ans[i][j];
            pow2[i][j] = ans[i][j];
        }
    }
    K--;
    while(K) {
        if(K & 1) {
            mult(temp, ans, pow2);
            memcpy(ans, temp, sizeof(temp));
        }
        mult(temp, pow2, pow2);
        memcpy(pow2, temp, sizeof(temp));
        K/=2;

    }

    int tot = 0;
    for(int i = 0; i < MN; i++) {
        for(int j = 0; j < MN; j++) {
            tot += ans[i][j];
            tot %= MOD;
        }
    }
    cout << tot << endl;

    return 0;
}

/*
4 2
0 1 0 0
0 0 1 1
0 0 0 1
1 0 0 0

*/