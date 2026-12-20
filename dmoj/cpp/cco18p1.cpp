// https://dmoj.ca/problem/cco18p1
// 2d dp I think
// me when taking input is more lines than the dp ._.
// AAAAAAAAAAAAAAAAAHHHHHHHHHH
// why does scanf take in \n separately
#include <bits/stdc++.h>
using namespace std;

const int MN = 1e3 + 5; // upper limit of 1000
int dp[MN][MN], gscore[MN], hscore[MN]; // dp[i][j] we have the up to the jth S game, and up to the ith T game ???
// Sometimes I just type and don't know what I'm doing. Sometimes it works. . .
char geese[MN], hawks[MN], newlineEater;

int main() {
    // Taking input looks jank to me
    int N;
    scanf("%d", &N);
    scanf("%c", &newlineEater);
    for (int i = 1; i <= N; i++){
        scanf("%c", &geese[i]);
        cout << "GEESE " << i << geese[i] << endl;
    }
    scanf("%c", &newlineEater);
    // geese[N + 1] = '\0';
    for (int i = 1; i <= N; i++) {
        scanf("%d", &gscore[i]);
    }
    scanf("%c", &newlineEater);
    // gscore[N + 1] = '\0';

    for (int i = 1; i <= N; i++){
        scanf("%c", &hawks[i]);
    }
    scanf("%c", &newlineEater);
    // hawks[N + 1] = '\0';
    for (int i = 1; i <= N; i ++){ // why < ? why <= normally? *visible confusion* (I feel like something is going to break because of this)
        scanf("%d", &hscore[i]);
    }
    scanf("%c", &newlineEater);
    // hscore[N + 1] = '\0';
    // printf("%d\n",N);

    for(int i = 0; i <= N + 1; i ++ ){ // why use a debugger when print statement exist?
        cout << geese[i] << endl;
    }
    // indexing starting at 0, so that means that [0][j] and [i][0] will always be 0
    for (int i = 1; i <= N+1; i++) {
        for (int j = 1; j <= N+1; j++) {
            cout <<  "i, j (" << i << ", " << j << ") also " << gscore[j] << geese[j] << " and " << hscore[i] << hawks[i] << endl;
            // main case? when then next 2 elements match
            if ((gscore[j] > hscore[i] && hawks[i] == 'L' && geese[j] == 'W') || (gscore[j] < hscore[i] && hawks[i] == 'W' && geese[j] == 'L')) {
                cout << j << " it's j and i " << i << " also " << gscore[j] << " and " << hscore[i] << endl;
                dp[i][j] = dp[i-1][j-1] + hscore[i] + gscore[j];
            }
            // Replace else with because it the match may not be higher thant the one before
            dp[i][j] = max({dp[i][j], dp[i][j-1], dp[i-1][j]});
            // else {
            //     // don't need to worry about term usage because the main case is i-1 j-1 not relying on [i][j-1] so it's fine
            //     // max of if not having 1 term in either direction should work  . . .
            //     dp[i][j] = max(dp[i][j-1], dp[i-1][j]);
            // }
        }
    }
    for (int i = 0; i <= N; i++){
        for (int j = 0; j <= N; j ++) {
            cout << dp[i][j];
        }
        cout << endl;
    }
    printf("%d\n", dp[N][N]);
    return 0;
}
/*
4
W L L W
1 2 3 4
L W W L
6 5 3 2
*/


/*
dp[i][j]    = . . .
gused[i][j] = . . . // tracks if the last element of g was used in dp[i][j]
hused[i][j] = . . . // tracks if the last element of h was used in dp[i][j]
      Geese (j)
0---1---2---3---4--+
1   0   0   0   0  |
2   0   7   8   8  | Hawks(i)
3   0  *7*  8   8  |
4   0   7   8  _14_|
* - dp[3][2] gused[i][j] is equal to true so it's max(dp[i-1][j], geese[j] + hawks[i] + dp[i-1][j-1]) ?
_ - dp[4][4] guesd[i][j] and hused[i][j] are false so the total is max(dp[i][j-1], dp[i-1][j],dp[i-1][j-1] + hawks[i] + geese[i])

so
start indexing of dp at [0][0], 0 of each element
for i = 1, i <= N, i++
    for j = 1, j <= N, j++

// Main case
if (gscore[j] > hscore[i] && hawks[i] == "L" && geese[j] == "W") || (gscore[j] < hscore[i] && hawks[i] == "W" && geese[j] == "L")
    dp[i][j] = dp[i-1][j-1] + hscore[i] + gscore[j]


This is not needed because i-1 j-1 already accounts for it, overcomplicated it
if hused[i][j] == true // always false for [i] = 1 or [j] = 1 I HOPE
    if geese[i][j] == geese[i][j-1] // same (win / lose)
        dp[i][j] += max(geese[i][j] - geese[i][j-1], 0) // if the new value is bigger then update it
        gused[i + 1][j] == true // The last value of geese that we have so far has been used (for when we update future states?)
if gused[i][j] == true
    if hused[i][j] == hused[i - 1][j]
        dp[i][j] += max(hawks[i][j] - hawks[i-1][j])

??
max({dp[i-1][j-1], dp[i][j-1], dp[i-1][j]})

*/