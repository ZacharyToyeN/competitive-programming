// https://codeforces.com/contest/1797/problem/B
// Seems like 2 flips and then comparision
// Can do compairsions between every tiles by n- x1, n - y1 = tile after flip, if they are the same
// do nothing other wise add to a counter. If the counter < k,

// missing a edge case

#include <bits/stdc++.h>
#define ll long long
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 1e3 + 2;

int graph[MN][MN];

int main () {
    cin.sync_with_stdio(0); cin.tie(0);
    int n, k, t;
    cin >> t;
    for(int _ = 0; _ < t; _++) {
        cin >> n >> k;
        int flips = 0;
        for (int i = 0; i < n; i ++) { // reset
            for (int j = 0; j < n; j++) {
                graph[i][j] = -1;
            }
        }

        for (int i = 0; i < n; i ++) { // input
            for (int j = 0; j < n; j++) {
                cin >> graph[i][j];
            }
        }
        int half = n / 2; // onyl need to check half, it will help for the 1e11 case which I will probably fail but c++ is SPEED
        for (int i = 0; i < half; i++ ){
            for(int j = 0; j < n; j++) {
                if (graph[i][j] != graph[n-i-1][n-j-1]) {
                    // cout << "flip " << i << ", " << j << endl;
                    flips++; // not equal so I need a flip
                    }
            }
        }
        if (n % 2 == 1) { // need to take care of the middle row
            for (int i = 0; i < half; i ++) {
                if (graph[half][i] != graph[half][n-i-1]) {
                    // cout << "flips " << i << ", " << half << endl;
                    flips++;
                }
            }
        }
        // cout << "Requires " << flips << " half is " << half << endl;
        if (k >= flips) {
            if ((k - flips) % 2 == 0) {// both have to be even or odd
                cout << "Yes\n";
            }
            else cout << "No\n";
        }
        else cout << "No\n";

    }

 
    return 0;
}
// Missing a edge case somewhere because I miss 1 case.