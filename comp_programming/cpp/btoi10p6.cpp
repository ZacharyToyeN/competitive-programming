// https://dmoj.ca/problem/btoi10p6
// Let's play some minesweeper !!!
// ahhhhhhhh
#include <bits/stdc++.h>
#define ll long long
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 600 + 2;

int grid[MN][MN];
int h, w;
char temp;
int main () {
    cin.sync_with_stdio(0); cin.tie(0);
    cin >> h >> w;
    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) {
            cin >> temp;
            grid[i][j] = (int)temp - (int)'0'; // convert to int?
        }
    }


    return 0;
}
