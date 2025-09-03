// https://dmoj.ca/problem/uhcc1p4

// ???
// I had a what was supposed to be a disty() be a distx()

#include <bits/stdc++.h>
#define ll long long
#define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 1e6 + 4;
int x[MN], y[MN];
int N;


int distx(int a) {
    int t = 0;
    for(int i = 0; i < N; i++) t += abs(a - x[i]);
    return t;
}

int disty(int a) {
    int t = 0;
    for(int i = 0; i < N; i++) t += abs(a - y[i]);
    return t;
}

int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);

    cin >> N;
    // int tot = 0;
    for(int i = 0; i < N; i++) cin >> x[i] >> y[i];
    sort(x, x+N);
    sort(y, y+N);

    int x1 = x[N/2];
    if(N % 2 == 0) x1 = round((double)(x[N/2]+x[N/2-1])/2.0);
    int xt = distx(x1); // X total

    int y1 = y[N/2];
    if(N % 2 == 0) y1 = round((double)(y[N/2]+y[N/2-1])/2.0);

    int yt = disty(y1); // Y total

    int xM = min(distx(x1-1),distx(x1+1)); // x move min value
    int yM = min(disty(y1-1),disty(y1+1)); // y move min value
    // if(xt+xM < yM+yt) tot = 2*xt + yM + yt; //choose which direction to move in
    // else tot = 2*yt + xM + xt;

    cout << min(2*xt + yM + yt, 2*yt + xM + xt) << endl;
    return 0;
}
// You need to just AC more

/*
4
-3 1
0 0
4 10
4 4

=46?

5
0 1 2 3 4
   N/2

*/