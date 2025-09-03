// https://dmoj.ca/problem/strategicarrays

/*
Test cases:
1: 1, [1]
2: 2, [1], [1, 2]
3: 4, [1], [1, 2], [1, 2, 3], [3]
4: 7, all prev + [1, 2, 3, 4], [1, 4], [3, 4]
5: 12, all prev + [1. . . 5], [5], [1, 2, 5], [1, 4, 5], [3, 4, 5]
6: 20 all + [1. . . 6], [1,4,5,6], [1,2,3,6], [1,2,5,6], [1,6], [3,4,5,6], [3,6], [5,6]
Is this fib but wierd????
increases of 1, 1, 2, 3, 5, 7 . . .
sum:         1, 2, 4, 7,12,20
so its the sum of the first n fib numbers ???

F(n+1) = f(n) + f(n-1) // sum fib?
// Regular fib
F(n) =  F(n-1) + F(n-2)
F(n-1) = F(n-1) + 0*F(n-2)

[1 1]
[1 0]

actual fib is 1, 1, 2, 3, 5, 8, 13, 21
sum:          1, 2, 4, 7,12,20
looks like it follows the pattern sum(n) = fib(n+2)-1

*/

#include <bits/stdc++.h>

#define int long long

using namespace std;

const int MOD = 1e9 + 7;
const int MN = 2;
int temp[MN][MN], pow2[MN][MN];

void multi(int t[MN][MN], int a[MN][MN], int b[MN][MN]) {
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
    int N;
    cin >> N;
    int ans[MN][MN] = {{1, 1},{1, 0}};
    memcpy(pow2, ans, (int)sizeof(ans));

    while(N) {
        if(N & 1) {
            multi(temp, ans, pow2);
            memcpy(ans, temp, (int)sizeof(temp));
        }
        multi(temp, pow2, pow2);
        memcpy(pow2, temp, (int)sizeof(temp));
        N /= 2;
    }
    cout << ans[0][0]-1 << endl;
    return 0;
}