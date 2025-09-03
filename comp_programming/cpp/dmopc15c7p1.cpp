// https://dmoj.ca/problem/dmopc15c7p1
// looks simple enough, just a lot of numbers

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 10 + 3;

int c[5];
int stuff[MN][4];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, time = 180;
    cin >> N;
    for (int i = 1; i <= 4; i++) cin >> c[i];
    for (int z = 0; z < N; z++) {
        cin >> stuff[z][0] >> stuff[z][1] >> stuff[z][2] >> stuff[z][3];
        // i only talks about c
        // p has a max of 10
        // s can just be compressed into 1 thing
        // t is important
        if (180 - stuff[z][2] < time) time = 180 - stuff[z][2];
    }
    for (int i = 0; i < N; i++) {
        // cout << time << " " << c[stuff[i][0]] << " " << stuff[i][3] << endl;
        if (stuff[i][1] == 10) cout << "0" << endl; // ok then
        else if (time - c[stuff[i][0]] * stuff[i][3] >= 0) cout << 10 - stuff[i][1] << endl;
        else cout << "The kemonomimi are too cute!" << endl;
    }

    return 0;
}
// You need to just AC more (this is now free motivation)


/*

3
1 3 6 1
2 1 0 20
3 3 0 1
4 9 75 12

*/