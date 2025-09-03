// https://dmoj.ca/problem/ccc09s5

// Probably sweeping in the wrong direction since all I did was swap N, and M

#include <iostream>
#include <cmath>
using namespace std;

const int MN = 3e4 + 4;
const int MNs = 1e3 + 3;

// sweep down MN
int diff[MNs][MN];
int cur[MN];


int main() {
    int N, M, K;
    cin >> N >> M >> K;
    for(int k = 0; k < K; k++) {
        int x, y, r, b;
        cin >> y >> x >> r >> b;
        x--;
        y--;

        for(int i = -r; i <= r; i++) {
            if(x+i < M && x+i >= 0) {
                diff[max(y-((int)floor(sqrt((double)r*r - (double)i*i))), 0)][x+i] += b;
                diff[min(y+((int)floor(sqrt((double)r*r - (double)i*i)))+1, MN)][x+i] -= b;
            }
        }
    }
    cout << "Value" << endl;

    int ans = 0, numAns = 0;
    for(int i = 0; i < M; i++) {
        for(int j = 0; j < N; j++) {
            cur[j] += diff[i][j];
            // cout << cur[j] << " ";
            if(cur[j] == ans) {
                numAns++;
            }
            else if(cur[j] > ans) {
                numAns = 1;
                ans = cur[j];
            }
        }
        // cout << endl;
    }

    // cout << "\ndiff\n";
    // for(int i = 0; i < M; i++) {
    //     for(int j = 0; j < N; j++) {
    //         cout << diff[i][j] << " ";
    //     }
    //     cout << endl;
    // }


    cout << ans << endl << numAns << endl;
    return 0;
}
// You need to just AC more

/*
3
5
3
1 3 2 5
3 1 2 7
5 1 1 5

*/