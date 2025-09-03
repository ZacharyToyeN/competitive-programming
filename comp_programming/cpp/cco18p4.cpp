// https://dmoj.ca/problem/cco18p4
// I'm not sure about this one

// Was thinking run binary search on every row and take the min for NlogN but it would take 232530000 calls
// not sure because log2(N^2) is ~43 ?
// ok so it seems that there is 1 minimum after testing, the question is how to search . . .
// Maybe enough queries??? 170 < 43*5 queries . . .

// Really hard to debug this because it doesn't show output until all input in complete
// endl + fflush is the solution

// dont need to check 5, only 3 checks needed
// mid + left OR right + up OR down
// because just checking if mid > left then must be in left side else in right side
#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 10;      // up   right
const int MOVES[2][2] = {{1,0},{0,1}};

int graph[MN][MN];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    // int points[5][2] = {{4,4}, {0, 5}, {8,10}, {2, 8}, {9,0}};
    // for(int i = 0; i < MN; i++) {for(int j = 0; j < MN; j++) {for(auto[x, y]: points) {graph[i][j] += abs(i-x) + abs(j-y);} }}
    // for(int i = 0; i < MN; i++) {for(int j = 0; j < MN; j++) {cout << graph[i][j] << " ";} cout << endl;}
    int R,C,k, guess = INF;
    cin >> R >> C >> k;
    int lx = 1, rx = R, ly = 1, ry = C;
    int midx = (R+1)/2, midy = (C+1)/2;

    while(lx < rx && ly < ry) {
        int middle, lowest, dirct[4]; //up,down,l,r
        cout << "? " << midx << " " << midy << endl;
        fflush(stdout);
        cin >> middle;
        k--;
        for(int i = 0; i < 2; i++) dirct[i] = INF;
        for(int i = 0; i < 2; i++) {
            if(!k) break; // out of moves
            int x2 = MOVES[i][0] + midx, y2 = MOVES[i][1] + midy;
            if(x2 > R || x2 <= 0 || y2 > C || y2 <= 0) continue;
            cout << "? " << x2 << " " << y2 << endl;
            fflush(stdout);
            cin >> dirct[i];
            k--;
        }
        lowest = middle;
        for(int i = 0; i < 4; i++) lowest = min(middle, dirct[i]);

        if(lowest == dirct[0]) rx = midx; // answer in top half
        if(lowest == dirct[1]) lx = midx + 1; // answer is bottom half
        if(lowest == dirct[2]) ry = midy; // answer in left half
        if(lowest == dirct[3]) ly = midy + 1; // answer in right half
        midx = lx + (rx - lx) / 2;
        midy = ly + (ry - ly) / 2;

        guess = min(guess, lowest);
    }
    // if(k <= 0) cout << "! " << guess << endl;
    cout << "! " << guess << endl;
    fflush(stdout);
    return 0;
}
// You need to just AC more (this is now free motivation)

/*
5 4 170
11
11
13
13
9
9
9
11
11
9
*/