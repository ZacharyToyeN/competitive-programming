// https://dmoj.ca/problem/cco18p4
// I'm not sure about this one

// Was thinking run binary search on every row and take the min for NlogN but it would take 232530000 calls
// not sure because log2(N^2) is ~43 ?
// ok so it seems that there is 1 minimum after testing, the question is how to search . . .
// Maybe enough queries???

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 10;
const int MOVES[4][2] = {{0,-1},{0,1},{-1,0},{1,0}};

int graph[1][10];



int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int points[4][2] = {{1, 2}, {1, 2}, {3, 2},{4, 0}};
    for(int i = 0; i < 5; i++) {for(int j = 0; j < 4; j++) {for(auto[x, y]: points) {graph[i][j] += abs(i-x) + abs(j-y);} }}
    for(int i = 0; i < 5; i++) {for(int j = 0; j < 4; j++) {cout << graph[i][j] << " ";} cout << endl;}

    return 0;
}
// You need to just AC more (this is now free motivation)