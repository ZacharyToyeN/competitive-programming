// https://dmoj.ca/problem/ccc04s5

// not a very cool problem

// AHHHHHHHHHhhH dp . . . I no longer see it
// state of most points possible at [i][j] in the array
// transition: move left to right, init first row, for each column for each cell
// check the max of (cell, moved down from cell x (x is above it), moved up from cell y (y is above it))
// for all cells x above it and cells y below it

// probably could be done in 1 dp array but im wierd

#include <bits/stdc++.h>

using namespace std;
const int MN = 103;

int dpU[MN][MN], dpD[MN][MN], dpR[MN][MN];
int a[MN][MN];

int main() {
    int N = -1, M = -1;
    while(N != 0 && M != 0) {
        cin >> N >> M;
        if(N == 0 && M == 0) break;
        for(int i = 0; i < MN; i++) {
            for(int j = 0; j < MN; j++) {
                dpU[i][j] = 0;
                dpD[i][j] = 0;
                a[i][j] = -1;
            }
        }

        for(int i = 0; i < N; i++) {
            for(int j = 0; j < M; j++) {
                char c;
                cin >> c;
                if(c == '*') a[i][j] = -1;
                else if(c == '.') a[i][j] = 0;
                else a[i][j] = (int)c - (int)'0';
            }
        }
        dpU[N-1][0] = a[N-1][0];
        dpR[N-1][0] = a[N-1][0];
        dpD[N-1][0] = a[N-1][0];
        // first row dp
        for(int i = N-2; i >= 0; i--) {
            if(a[i][0] != -1 && dpU[i+1][0] != -1) dpU[i][0] = dpU[i + 1][0] + a[i][0];
            else dpU[i][0] = -1;
            dpR[i][0] = dpU[i][0];
        }

        for(int j = 1; j < M; j++) {
            for(int i = 0; i < N; i++) { // dp moving over a row
                dpR[i][j] = dpR[i][j-1];
            }

            // dpD[0][j] = dpR[0][j] + a[0][j];
            // ok it needs a third for loop
            for(int i = 0; i < N; i++) { // dp down
                if(a[i][j] == -1 || dpR[i][j] == -1) continue;
                int pos = dpR[i][j];

                // cout << "Down for " << i << " " << j << ": " << pos << endl;
                for(int k = i; k < N; k++) {
                    if(a[k][j] == -1) break;
                    pos += a[k][j];
                    // cout << "down now " << pos << endl;
                    dpD[k][j] = max(pos, dpD[k][j]);
                }
            }

            // dpU[N-1][j] = dpR[N-1][j] + a[N-1][j];
            for(int i = N-1; i >= 0; i--) { // dp up
                if(a[i][j] == -1 || dpR[i][j] == -1) continue;
                int pos = dpR[i][j];
                for(int k = i; k >= 0; k--) {
                    if(a[k][j] == -1) break;
                    pos += a[k][j];
                    dpU[k][j] = max(pos, dpU[k][j]);
                }
            }

            for(int i = 0; i < N; i++) {
                if(a[i][j] <= -1) {
                    dpR[i][j] = -1;
                    continue;
                }
                // dpR[i][j] = max(dpR[i][j] + a[i][j], max(dpU[i][j], dpD[i][j]));
                dpR[i][j] = max(dpU[i][j], dpD[i][j]);
            }
        }
        cout << dpR[N-1][M-1] << endl;

        // cout << "\nRight \n"; for(int i = 0; i < N; i++) {for(int j = 0; j < M; j++){cout << dpR[i][j] << " ";}cout << endl;}
        // cout << "\nUp \n";
        // for(int i = 0; i < N; i++) {for(int j = 0; j < M; j++){cout << dpU[i][j] << " ";}cout << endl;}
        // cout << "\nDown \n";
        // for(int i = 0; i < N; i++) {for(int j = 0; j < M; j++){cout << dpD[i][j] << " ";}cout << endl;}
    }


    return 0;
}
// You need to just AC more
/*
5 10
..3.......
..........
..7.**....
.9**...1..
..8..9....
0 0


5 10
..........
1.........
....**....
..**......
..........
0 0


2 2
99
88
0 0

2 3
927
150
0 0

Expected 19

Blocked out 9s
5 10
.199*9.2*.
..99*9.*4.
..99**.3..
..**......
..........
0 0

Expected: 8


Threading the needle
5 10
..99*...**
..***...9.
..1.7...*.
..***.....
....6..*..
0 0

Expected: 17


5 4
.***
.*9.
.**.
....
.*..
0 0

0 0  9 18 -1 0 8  8 -1 -1
0 0 -1 -1 -1 0 8  8 17 17
0 0  1  1  8 8 8  8 -1  0
0 0 -1 -1 -1 0 8  8  8  8
0 0  0  0  6 6 8 -1  0  8
*/