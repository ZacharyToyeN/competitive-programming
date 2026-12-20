// https://dmoj.ca/problem/dmopc22c5p1
// Haven't done any programming for a while so I'll probably fail. . .
// I though it was some cool math. . guess just brute force
// I'm really rusty
#include <bits/stdc++.h>
#define ll long long
#define int long long
#define endl "\n"
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 1e6;

int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N;
    cin >> N;
    int twos = 1, maxNum = 0, posNum;
    if (N <= 3) {
        cout << 0 << endl;
        return 0;
    }

    for (int i = 0; i < N / 2; i++) { // loop through every 2
        int ones = N - twos * 2;
        if ((ones - 2) >= 0) posNum = ones * (ones - 1)/2 * twos;
        else posNum = -1;
        // binomial expansion??? !n/!k(n-k)!
        // but k is always 2 so
        // !n/!k(n-2)!
        // so n * n-1/2! ?
        if (posNum > maxNum) maxNum = posNum;
        twos++;
    }

    cout << maxNum << endl;

    return 0;
}
// 3 = 0
/*
Strategy is all 1s and one 2
4 = 1
5 = 3 triangular numbers? (# - 3, for 1, 1, 2)
6 = 6
7 = 10
8 = 15 (2, 1, 1, 1, 1, 1, 1)
9 = 21 (2, 1, 1, 1, 1, 1, 1, 1) 7 ones (level 6)
Strategy changes now all 1s and two 2s
10 = 30 (2, 2, 1, 1, 1, 1, 1, 1) now 6 ones
11 = 42 (2, 2, 1, 1, 1, 1, 1, 1, 1)
12 = 56 (2, 2, 1, 1, 1, 1, 1, 1, 1, 1) 8 ones
13 = 72 (2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1) 9 ones
14 = 90 (2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1) 10 ones (level 9)
15 = 110 (2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1) 11 ones
16 = 135 (2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1) 10 ones (level 9)
Lose 2 terms and multiple by number of 2s

This should be done when (total/(num of 2s) - (number of 1s - 1)) * (num of 2s + 1)
> total + number of 1s

3 probably comes in somewhere but idk

*/


// You need to just AC more (this is now free motivation)