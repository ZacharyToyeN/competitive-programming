// https://dmoj.ca/problem/fibonacci

// Start with [[0, 1],[1, 1]]
// Then for the fib sequence
// [1st term, 2nd term]
// [2nd term, 3rd term]

// The fibonacci sequence can be represented by a system of equations
// Fn = Fn-1 + Fn-2
// Fn-1 = Fn-1 + 0 (What? *confusion*)

// so by multiplying this matrix reapeatedly we increase the terms in the sequence by 1 each time
// if it was multipled by this matrix to the nth power I suppose all terms would increase to the i + n term?
// to take advantage of this we can decompose N into its power of 2
// and multiple it by each power of 2 that is part of the decomposition?

// nvm long long can't hold a number thats 1e19

#include <bits/stdc++.h>
#define int long long

using namespace std;

int MN = 1e6 + 6;
int MOD = 1e9 + 7;

int mat[3][3] = {{0, 1},{1, 1}};
int ans[3][3] = {{0, 1},{1, 1}};
int temp[3][3];


int32_t main() {
    string n, result = "";
    cin >> n;
    while(n.length()) {

        // Divide n by 2 manually
        int rem = 0; // remainder
        result = "";
        for(int i = 0; i < n.length() ; i++) {
            int num = n[i] - '0' + rem * 10;
            rem = num % 2;
            if(i == 0 && num / 2 == 0) continue;
            result += to_string(num / 2);
        }
        n = result;

        // comparing the last bit of N, if it's 1, then this if statement is true
        if(rem) {
            // multiple by the currently multiple of 2
            memcpy(temp,ans,(int)sizeof(ans));
            for(int i = 0; i < 2; i++) {
                for(int j = 0; j < 2; j++) {
                    ans[i][j] = 0;
                    for(int k = 0; k < 2; k++) {
                        ans[i][j] += (temp[i][k] * mat[k][j]) % MOD; // right???
                        ans[i][j] %= MOD;
                    }
                }
            }
        }
        // multiple the matrix by itself to create the next power of 2 increment
        memcpy(temp,mat,(int)sizeof(mat));
        // dot product of first matrix row and second matrix column, gives mat[row][column]
        for(int i = 0; i < 2; i++) {
            for(int j = 0; j < 2; j++) {
                mat[i][j] = 0;
                for(int k = 0; k < 2; k++) {
                    mat[i][j] += (temp[i][k] * temp[k][j]) % MOD; // right???
                    mat[i][j] %= MOD;
                }
            }
        }
    }
    cout << ans[0][0] << endl;

    return 0;
}