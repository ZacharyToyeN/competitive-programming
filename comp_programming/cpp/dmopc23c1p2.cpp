// https://dmoj.ca/problem/dmopc23c1p2
// https://lichess.org/editor/pPpPpPpP/PpPpPpPp/pNnPpNnP/PnNpPnNp/pNnPpNnP/PnNpPnNp/pPpPpPpP/PpPpPpPp_w_-_-_0_1?color=white

// So much construction
// Anyways I think I found a way, if not I can check every square then place knights but this might work

// ok nvm we going with a group of 4 knights placement
// https://www.apronus.com/chess/pgnviewer/?w=12&h=12
// playing with chess editiors helps

// ok number of knights isn't the problem, coverage is?

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 2e3 + 4;

const int MOVES[8][2] = {{-2,1},{2,1},{-2,-1},{2,-1},{1,2},{-1,-2},{-1,2},{1,-2}};
int board[MN][MN];
bool check[MN][MN];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N;
    // int count = 0;
    cin >> N;
    int parody = 4, change = 0, tick = 0;
    for(int i = 0; i < N; i++) {
        if((i + 4) % 5 != 0 && (i + 4) % 5 != 1 &&
            !((N % 5 == 1 || N % 5 == 2 || N % 5 == 0) && (i == N - 2 || i == N - 1))) { // Don't worry about it
            for(int j = 0; j < N; j++) cout << 0 << " ";
            cout << endl;
        }
        else {
            for(int j = 0; j < N; j++) {
                if(((j+parody) % 6 == 0 || (j+parody) % 6 == 1) ||
                    (j == N - 2 && ((j+parody) % 6 == 3 || (j+parody) % 6 == 4 || (j+parody) % 6 == 5)) ||
                    (j == N - 1 && ( (j+parody) % 6 == 4 || (j+parody) % 6 == 5))) {
                    // count++;
                    cout << 1;
                    board[i][j] = 1;
                }
                else {
                    cout << 0;
                    board[i][j] = 0;
                }

                if(j < N-1) {
                    cout << " ";
                }
            }
            cout << endl;
            tick++;
            if(tick % 2 == 0) {
                if(change == 0) {
                    change = 1;
                    parody = 0;
                }
                else {
                    change = 0;
                    parody = 4;
                }
            }
        }
    }


    // for(int i = 0; i < N; i++ ) {
    //     for(int j = 0; j < N; j++) {
    //         if(board[i][j] == 1) continue;
    //         bool notFound = true;
    //         for(auto move: MOVES) {
    //             int x = i + move[0], y = j + move[1];
    //             if(x < 0 || x >= N || y < 0 || y >= N) continue;
    //             if(board[x][y] == 1) {
    //                 notFound = false;
    //                 break;
    //             }
    //         }
    //         if(notFound) {
    //             cout << "Error: not attacked at ("  << i << ", " << j << ")" << endl;
    //         }
    //     }
    // }

    // cout << count << " count" << endl;
    return 0;
}
// You need to just AC more (this is now free motivation)

/*

0 0 0 0 0 0 0 0 0
0 0 1 1 0 0 0 1 1
0 0 1 1 0 0 0 1 1
0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0
1 1 0 0 0 0 1 1 0
1 1 0 0 0 0 1 1 0

*/