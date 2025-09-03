// https://dmoj.ca/problem/dmopc22c4p1
// sanity check needed
// No way this is 5p, stupid indexing with 1 to M + 1
// then being non inclusive on left and right ranges. . .

// get difference and second difference then the upper limit is the highest second difference
// note can moves classes to the front, aka -1 but that shouldn't matter. . .

#include <bits/stdc++.h>
// #define ll long long
#define int long long
#define endl "\n"
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 1e6 + 5;

int times[MN];

int32_t main () {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, M, K;
    cin >> N >> M >> K;
    int highest = -1;
    for (int i = 0; i < N; i++) cin >> times[i];

    for (int i = 0; i < N; i++) {
        int possible = 0;
        if (i - 2 >= 0) {
            possible = min(times[i] - times[i - 2], times[i] - times[i - 1] + K);
            if (possible > highest) highest = possible;
        }
        if (i + 2 < N) {
            possible = min(times[i + 2] - times[i], times[i + 1] - times[i] + K); // hits the end or doesn't
            if (possible > highest) highest = possible;
        }
        // cout << "Highest is " << highest << endl;
    }
    // cout << "Highest is " << highest << endl;
    // Edge cases
    // should work
    if (N == 1) {//  Upper bound                Lower bound (0 - first + K)
        highest = max(M - max(times[0] - K, (int)0) + 1, min(times[0] + K, M));
    }
    //                     left most bound (0 - i)          middle bound (move 1 as far as possible then take distance)     right bound (extend right most) subtract left
    else if (N == 2) {
        highest = max(highest, min(times[0] + K, times[1]));
        // cout << "High " << highest << endl;
        highest = max(highest, times[1] - max(times[0] - K, (int) 0)); // movemenet of the left element
        // cout << "High " << highest << endl;
        highest = max(highest, min(times[1] + K, M + 1) - times[0]); // movement of the right element
        // cout << "High " << highest << endl;
        highest = max(highest, M - max(times[1] - K, times[0]) + 1); // stupid +1 is stupid
        // cout << "High " << highest << endl;
        /*
        2 10 1
        3 6

        2 10 2
        1 7

        2 10 2
        9 10
        */
    }
    else { // most left and right bounds
        // cout << "High " << highest << endl;
        highest = max(highest, M - max(times[N - 1] - K, times[N - 2]) + 1);
        // cout << "High " << highest << endl;
        highest = max(highest, min(times[0] + K, times[1]));
        // cout << "High " << highest << endl;
        highest = max(highest, times[1] - max(times[0] - K, (int)0)); // because it can go to 0
        // cout << "High " << highest << endl;
    }
    cout << highest - 1 << endl;
    return 0;
}

