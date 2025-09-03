// https://dmoj.ca/problem/dmopc15c1p5
// 2d prefix array, never used one before

// Precomputation? Maybe maybe
// You need to just AC more - Balint
#include <bits/stdc++.h>
#define ll long long
// #define int long long 
#define endl "\n"
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 250 + 5;

int scales[MN][MN], prefix[MN][MN];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int W, H, N;
    cin >> H >> W >> N;
    for (int i = 1; i <= W; i++) {
        for (int j = 1; j <= H; j++) cin >> scales[i][j];
    }
    prefix[1][1] = scales[1][1]; // start point
    for (int i = 2; i <= H; i++) prefix[1][i] = prefix[1][i - 1] + scales[1][i]; // top row
    for (int j = 2; j <= W; j++) {
        prefix[j][1] = prefix[j - 1][1] + scales[j][1]; // left column
    }

    for (int i = 2; i <= W; i++) {
        for (int j = 2; j <= H; j++) {
            // cout << "At" << i << ", " << j << endl;
            prefix[i][j] = prefix[i - 1][j] + prefix[i][j - 1] + scales[i][j] - prefix[i - 1][j - 1];
        }
    }
    // output: prefix array DEBUG
    // for (int i = 0; i <= W+1; i++) {
    //     for (int j = 0; j <= H+1; j++) {
    //         cout << prefix[i][j] << "\t";
    //     }
    //     cout << endl;
    // }
    vector<pair<int, int>> rectangles;
    int counter = N;
    for (int height_diff = 0; height_diff < N; height_diff++) { // [min(i + h_diff, H - 1)][min(j + counter, W - 1)]
        while (((height_diff+1) * (counter+1)) > N) counter--;
        if (counter < 0) continue;
        rectangles.push_back(make_pair(height_diff, counter));
    }

    int ans = 0;
    // solve
    for (int i = 1; i <= W; i++) {
        for (int j = 1; j <= H; j++) {
            // cout << "AT: (" << i << ", " << j << ")" << endl;
            for (auto rect: rectangles) { // [min(i + h_diff, H - 1)][min(j + counter, W - 1)]
                int x = min(i + rect.first, W);
                int y = min(j + rect.second, H);
                int total = prefix[x][y] - prefix[i-1][y] - prefix[x][j-1] + prefix[i-1][j-1];
                if (total > ans) {
                    ans = total;
                }
            }

        }
    }
    cout << ans << endl;
    return 0;
}

/*
5 6 7
1 1 1 1 1
1 1 1 1 1
1 1 0 0 0
1 1 0 2 0
1 1 0 0 8
1 1 1 1 9

*/

// Full rectangle - side - side + corner because it was subtracted twice
// prefix[c][d] - prefix[a][d] - prefix[b][c] + prefix[a][b]
// For every point, find the farthest rectangle, then sweep from upper right to straight down
// eg
// Let's say area is 6
//(. . . . .)
// . . . . .
// . . . . .
// . . . . .
// . . . . .

//(. . .). .
//(. . .). .
// . . . . .
// . . . . .
// . . . . .

//(. .). . .
//(. .). . .
//(. .). . .
// . . . . .
// . . . . .

//(.). . . .
//(.). . . .
//(.). . . .
//(.). . . .
//(.). . . .

// for every single point

// point [i][j]
// start with [i][min(j + N, W - 1)]
// int counter = N;
// for (int h_diff = 0; h_diff < N; h_diff++) {
//      while (h_diff * counter > N) counter--; // make sure it's less than or equal to N
//      then take the prefix of (i, j) and [min(i + h_diff, H - 1)][min(j + counter, W - 1)]
// }
// Might be too slow