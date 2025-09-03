// https://dmoj.ca/problem/cco15p1

// sort first
// min is sum of difference from water -> max, then water -> min
// max is using 2 pointers and the max of
// abs(pointer1 - temp), abs(pointer2 - temp), abs(pointer1 - water), abs(pointer2 - water)
// then move the pointers

// ok moving from left to W to left is useless because the answer is the same
// that should mean that removing crackers with temp == to water is wrong
// looks like taking the move that nets the most temp difference in 1 at all times might not be optimal because of test case
// turning point is redundant

// maybe going from l to r to l to r is optimal because most temp diff doesn't work

// oops screwed up formatting
#include <bits/stdc++.h>
#define ll long long
#define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 1e5 + 2;

int crackers[MN];

int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, W, minVal = 0, maxVal = 0, maxVal2 = 0;
    cin >> N >> W;
    for(int i = 0; i < N; i++) {
        cin >> crackers[i];
    }
    sort(crackers, crackers+N);

    // min val
    if(W < crackers[0]) minVal += crackers[0] - W;
    for(int i = 0; i < N-1; i++) {
        // Turning point
        if(crackers[i] <= W && crackers[i+1] >= W) {
            minVal += abs(W - crackers[i]) + abs(crackers[i+1]-W);
            // cout << abs(W - crackers[i]) <<  " " << abs(crackers[i+1]-W) << endl;
        }
        // sum of differences
        else {
            minVal += abs(crackers[i+1]-crackers[i]);
            // cout << crackers[i+1]<< " " << crackers[i] << endl;
        }
        // cout << "Minval: " << minVal << endl;
    }
    if(W > crackers[N-1]) minVal += W - crackers[N-1];

    // Max
    // moved to the left first
    int p1 = 1, p2 = N-1, curTemp = crackers[0], nextSide = 1; // 0 for pointer1, 1 for pointer2
    maxVal += abs(W - crackers[0]);
    while(p1 <= p2) {
        // cout << "NEXT SIDE " << nextSide << endl;
        // cout << "pl " << p1 << " pr " << p2  << " temp is " << curTemp << " max is " << maxVal << endl;
        int maxt = 0, idx;
        if(nextSide) idx = p2, p2--;
        else idx = p1, p1++;
        // cout << "temp -> w -> idx " << (abs(crackers[idx] - W)) << endl;
        // cout << "temp ->      idx " << (abs(crackers[idx] - curTemp)) << endl;

        // max temp, pointer movement, same modifier
        // if(abs(crackers[idx] - W) > maxt) { // move to water then to the left pointer
        maxt = abs(crackers[idx] - W);

        // }
        if(abs(curTemp - crackers[idx]) > maxt) { // move to the left pointer
            maxt = abs(curTemp - crackers[idx]);
        }
        curTemp = crackers[idx];
        nextSide = (nextSide+1)%2;
        maxVal += maxt;
    }

    p1 = 0, p2 = N-2, curTemp = crackers[N-1], nextSide = 0;
    maxVal2 += abs(crackers[N-1] - W);
    while(p1 <= p2) {
        // cout << "NEXT SIDE " << nextSide << endl;
        // cout << "pl " << p1 << " pr " << p2  << " temp is " << curTemp << " max is " << maxVal2 << endl;
        int maxt = 0, idx;
        if(nextSide) idx = p2, p2--;
        else idx = p1, p1++;
        // cout << "temp -> w -> idx " << (abs(crackers[idx] - W)) << endl;
        // cout << "temp ->      idx " << (abs(crackers[idx] - curTemp)) << endl;
        // max temp, pointer movement, same modifier
        if(abs(crackers[idx] - W) > maxt) { // move to water then to the left pointer
            maxt = abs(crackers[idx] - W);
        }
        if(abs(curTemp - crackers[idx]) > maxt) { // move to the right pointer
            maxt = abs(curTemp - crackers[idx]);
        }
        curTemp = crackers[idx];
        nextSide = (nextSide+1)%2;
        maxVal2 += maxt;
    }

    cout << minVal << " " << max(maxVal, maxVal2) << endl;
    return 0;
}
// You need to just AC more (this is now free motivation)

/*
3 20
18
25
25

3 20
18
25
18

5 20
10 13 20  20 39

20 -> 10 -> 39 -> 13 -> 20 -> 20
0     10    39    65    72    72
but wait
20 -> 10 -> 20 -> 13 -> 39 -> 20
0     10    20    27    53    72
oh its the same . . .

*/