// https://dmoj.ca/problem/dmopc20c1p4

// ok so just find a bunch of equations and make a matrix

// Adults = A
// children that are n month until becoming adults = c(n-1)

// this cycle = last cycle [transformation]
// A = A + c(n-1)
// c(n-1) = c(n-2)
// c(n-2) = c(n-3)
// . . . .
// c(1) = c(0)
// c(0) = A

// so can I just put all the equations into a matrix?

// +1 <-----T times----->
// [1 1 0 0 0 0 . . . . 0] |
// [0 0 1 0 0 0 . . . . 0] |
// [0 0 0 1 0 0 . . . . 0] T+1 times
// . . . . .               |
// [K 0 0 0 0 0 . . . . 0] |



// for t = 1
// A(n) = A(n-1) + cn-1(n-1)
// cn-1(n) = K * A(n-1) + 0
// [1 1 0]
// [K 0 0]

// Starting
// [adult, 1 month before adult, 2 months, 3 months. . . . T months]
// [C 0 0]
// [0 0 0]

// Ok that starting doesn't work?
// multiplying the answer by the number of adult crabs works, because its like multplying the matrix by a constant???

// N fits in long long :)

#include <bits/stdc++.h>

#define int long long
using namespace std;

const int MN = 100 + 3;
const int MOD = 1e9 + 7;
int pow2[MN][MN];
int ans[MN][MN];
int temp[MN][MN];

// puts the results of a * b in result
void mult(int result[MN][MN], int a[MN][MN], int b[MN][MN]) {
    for(int i = 0; i < MN; i++) {
        for(int j = 0; j < MN; j++) {
            result[i][j] = 0;
            for(int k = 0; k < MN; k++) {
                result[i][j] += a[i][k] * b[k][j];
                result[i][j] %= MOD;
            }
        }
    }
}

int32_t main() {
    int K, C, T, N;
    cin >> N >> K >> T >> C;

    for(int i = 0; i < T; i++) pow2[i][i+1] = 1;
    pow2[0][0] = 1;
    pow2[T][0] = K; // number of children made
    memcpy(ans, pow2, (int)sizeof(pow2));

    if(N == 1) {
        cout << (C * 2) % MOD << endl;
        return 0;
    }
    N-=2;
    while(N) {
        if(N & 1) {
            mult(temp, ans, pow2);
            memcpy(ans, temp, (int)sizeof(temp));
        }
        mult(temp, pow2, pow2);
        memcpy(pow2, temp, (int)sizeof(temp));
        N >>= 1;
    }
    int tot = (ans[0][0] * 2 * C) % MOD;
    for(int i = 1; i <= T; i++) tot =( tot+ ans[i][0]*C) % MOD;
    cout << tot << endl;

    return 0;
}

/*
4 2 1 1

16

5 2 1 1
11 * 2 + 10 = 32
*/