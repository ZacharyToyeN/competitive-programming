// https://dmoj.ca/problem/2dperm
// Couldn't solve the questions so he made another question he couldn't solve

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MOVES[4][2] = {{0,1},{0,-1},{1,0},{-1,0}};
const int MN = 5000;
const int MOD = 1e9 + 7;

int main() {
    cin.sync_with_stdio(0); cin.tie(0);

    return 0;
}
// You need to just AC more


// Valid combos
// Obersvations:
// AxB == BxA
// 1xn = 1
// 1 and n where n = axb are locked to the top left and bottom right corners.
// Numbers are symmetric by the halfway point.

// 2x2 = 2 placements for 2,3
// 2x3 = 1p for 1,6 | 2p for 2, 5 | 4p for 3, 4
// [1, 2, 3] [1, 3, 4] [1, 2, 4] [1, 2, 5] [1, 3, 5]
// [4, 5, 6] [2, 5, 6] [3, 5, 6] [3, 4, 6] [2, 4, 6]
// 2x4 = 1p for 1,8 | 2p for 2,7 |
// [1, 2, 3, 4] [x, x, 4, 4] [1, 2, 3, 4]
// [5, 6, 7, 8] [4, 4, x, x] [5, 6, 7, 8]
// 2x5 =
// [1, 2, 3, 4, 5] [x, x, 4, 4, 4]
// [6, 7, 8, 9, A] [4, 4, x, x, x]


// 2 x 4
// [1, 2, 3, 4]
// [5, 6, 7, 8]
// 1 - Trival: 1
// 8 - Trival: 1

// [1, 2, x, x]
// [2, x, x, x] #2 = 2

// [1, 2, 3, x]
// [3, 3, x, x] #3 = 3

// [1, 2, 3, 4]
// [4, 4, 4, x] #3 = 3


// the nth number can placed right OR below any previous number nvm
// There must be a distance N between the nth number 1 AND axb.
// the min distance between is ceil(((axb-n) - #col-1 - (row# - #rows) * len(row) -1(if row#-#rows) ) / #col)



/// Just calculate the number of square that are the number can't be on by finding min dist from number n to 1, and N.
// Then total - can't be on = number!!!!!!!!!!!

// Implementing that will not be fun unless I can simplify

