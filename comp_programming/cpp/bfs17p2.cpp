// https://dmoj.ca/problem/bfs17p2

// probably some kind of math
// if you have a lot of 1 color then put that color then a diff then repeat.

// wait just you the color that you have the most of, but thats no the last used
// seems too simple

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 0;

unordered_map<string, int> cTi = {{"red", 1},{"orange",2},{"yellow",3},{"green",4},{"blue",5},{"black", 6}};
int colors[10];


int main() {
    cin.sync_with_stdio(0); cin.tie(0);

    int N;
    cin >> N;
    for (int i = 0; i < N; i++) {
        string a;
        cin >> a;
        colors[cTi[a]]++;
    }
    // now I have a list of the freq of each color
    int mlen = 0, lastCol = -1;
    for (int i = 0; i < N; i++) {
        int high = -1;
        for (int idx = 1; idx < 7; idx++) {
            if(colors[idx] > high && idx != lastCol && colors[idx] != 0) high = idx;
        }
        lastCol = high;
        if (high == -1) break;
        colors[high]--;
        mlen++;
    }
    cout << mlen << endl;

    return 0;
}
// You need to just AC more (this is now free motivation)