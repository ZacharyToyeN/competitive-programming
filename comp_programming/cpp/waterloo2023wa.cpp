// https://dmoj.ca/problem/waterloo2023wa

// construction
// Probably can be brute forced max board size is 4096


#include <bits/stdc++.h>
using namespace std;

const int INF = 0x3f3f3f3;
const int MN = 64;

int h[MN + 3][MN + 3];

int main() {
    cin.sync_with_stdio(0);
    cin.tie(0);
    int T;
    cin >> T;
    for(int t = 0; t < T; t++) {
        int N;
        cin >> N;
        for(int i = 0; i < N; i++) {
            for(int j = 0; j < N; j++) {
                cin >> h[i][j];
            }
        }
        



    }

    return 0;
}
/*

 1 2 3
 4 5 6
 7 8 9

 4 5 2
 3 6 1
 9 7 8

*/