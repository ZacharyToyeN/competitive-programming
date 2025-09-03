// https://dmoj.ca/problem/ccc07s5

// Got it, since all the balls are the same size, I can put them down from left to right

// state: Let dp[i][j] be the number of points you can get using up to i balls, up to the jth pin
// Transition: max(dp[i - 1][j], dp[i-1][j-BALL SIZE] + prefix[i]-prefix[i-BALL SIZE], dp[i][j-1])
// The same as using 1 less ball, hitting the pins from i-BALL SIZE to i and the best score with 1 less ball and up to i-BALL SIZE pins, using 1 less pin
// It's optimal to never have balls overlap because there are only non-negative values

// Missing a critical if statement. . . which leads to negative indexing of the dp array. . .
// how did this pass 2 cases?

#include <bits/stdc++.h>
#define int long long
using namespace std;
const int MN = 30000 + 500 + 4;
int pins[MN], prefix[MN]; // 1-based indexing
int dpA[MN], dpB[MN]; // memory optimization?
// returns prefix l, r left exlcusive and right inclusive . . .
int get(int l, int r) {
    if(l >= r) return 0;
    return prefix[r] - prefix[l];
}

int32_t main() {
    int T;
    cin >> T;
    for(int t = 0; t < T; t++) {
        int current = 0; // dpA is 0, dpB is 1
        for(int i = 0; i < MN; i++) {
            dpB[i] = 0;
            dpA[i] = 0;
        }
        // n = num pins, k = num balls, w = width ball
        int N, K, W;
        cin >> N >> K >> W;
        for(int i = 1; i <= N; i++) cin >> pins[i];
        for(int i = 1; i <= N; i++) prefix[i] = prefix[i - 1] + pins[i];
        // using just 1 ball
        for(int i = 1; i <= N; i++) dpA[i] = max(get(max((int)0, i-W), min(i, N)), dpA[i-1]);


        for(int i = 0; i < K - 1; i++) {
            // Switching which array is in use instead of keeping a last/current array and copying
            if(current == 0) {
                for(int j = 1; j <= N; j++) {
                    dpB[j] = max(dpA[j],dpB[j-1]);
                    if(j - W > 0) dpB[j] = max(dpB[j], dpA[j-W] + get(max(j-W, (int)0), min(j, N)));
                }
                current = 1;
            }
            else { // current is 1
                for(int j = 1; j <= N; j++) {
                    dpA[j] = max(dpB[j],dpA[j-1]);
                    if(j - W > 0) dpA[j] = max(dpA[j], dpB[j-W] + get(max(j-W, (int)0), min(j, N)));
                }
                current = 0;
            }
        }

        if(current == 1) cout << dpB[N] << endl;
        else cout << dpA[N] << endl;
    }

    return 0;
}
/*
1
29 3 3
100 2 3 4 5 6 7 8 9 105 43 3 7 32 7 5 3 48 4 3 89 584 374 84 3 9 3 67 84

                  T  T   T                     T   T   T         T T   T
584+374+84 + 105+43+9 + 67+84+3 =  1353 ATLEAST

1
100 5 3
37 25 90 55 58 81 20 33 79 1 50 88 36 81 80 32 34 25 66 84 48 37 13 26 27 19 4 11 34 17 91 96 90 59 46 6 92 14 93 62 98 22 22 89 21 88 27 28 64 54 89 87 65 95 21 61 60 94 67 34 58 13 73 25 3 34 27 12 21 76 63 8 16 64 86 18 92 68 15 53 28 87 10 76 12 27 8 88 29 35 71 7 93 69 51 97 57 67 90 96

1
10 1 10
1 2 3 4 5 6 7 8 9 10

1
10 3 1
1 1 3 3 10 11 12 1 1 1

*/