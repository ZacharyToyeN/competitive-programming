// why didn't i get free subtask
#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 5e3 + 5;

int main () {
    cin.sync_with_stdio(0); cin.tie(0);
    int total = 0;
    int t;
    cin >> t;
    for (int i = 0; i < t; i++) {
        int temp;
        cin >> temp;
        total += log2(temp);
    }
    if (total % 2 == 0) cout << "ALICE" << endl; // swap parity??
    else cout << "BOB" << endl;

    return 0;
}

/*
3
4 4 32


6 Moves
A
B
A
B
A
B

Bob wins
*/










// // https://dmoj.ca/problem/dmopc22c4p1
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
        int maximum  = 0;
        int possible = 0;
        if (i - 2 >= 0) {
            maximum = times[i] - times[i - 2];
            possible = min(maximum, times[i] - times[i - 1] + K);
        }
        // cout << "Maximum is " << maximum << endl;
        // cout << "Possible 1 " << possible << endl;
        cout <<times[i ] << " " << times[i - 1] << endl;
        maximum = 0;
        if (i + 2 < N) {
            maximum = times[i + 2] - times[i]; // longest
            // cout << "Maximum is " << maximum << endl;
            possible = max(possible, min(maximum, times[i + 1] - times[i] + K)); // hits the end or doesn't
        }
        // cout << "Pos 2 " << possible << endl;
        if (possible > highest) highest = possible;
        // cout << "1Highest is now " << highest << endl;
    }
    // Edge cases
    if (N == 1) {//  Upper bound                Lower bound (0 - first + K)
        highest = max(M - max(times[0] - K, (int)0), min(times[0] + K, M));
    }
    //                     left most bound (0 - i)          middle bound (move 1 as far as possible then take distance)     right bound (extend right most) subtract left
    else if (N == 2) {
        highest = max(highest, min(times[0] + K, times[1]));
        // cout << "High " << highest << endl;
        highest = max(highest, times[1] - times[0] + min(max(times[0], M - times[1]), K));
        // cout << "High " << highest << endl;
        highest = max(highest, min(times[1] + K, M) - times[0]);
        // cout << "High " << highest << endl;


    }
    else { // most left and right bounds
        highest = max(highest, M - max(times[N - 1] - K, times[N - 2]));
        highest = max(highest, min(times[0] + K, times[N + 1]) - 1);
    }


    cout << highest - 1 << endl;

    return 0;
}

/*
10 100 0
1 5 23 45 55 56 70 80 99 100


2 10070 200
6 34


5 300000 0
9 9 10 16 20000

*/