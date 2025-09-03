// https://dmoj.ca/problem/dmpg16s4
// Starting from scratch again

// Just math?

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 1e5 + 3;
const int MOD = 1e9 + 7;

int preq[MN]; // 1 based indexing
int dp[MN];

int dfs(int s) {
    for(auto  )
}

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N;
    cin >> N;
    for(int i = 1; i <= N; i++) cin >> preq[i];
    int tot = 1;
    for(int i = 1; i <= N; i++) {
        if(dp[i] != 0) continue;
        if(preq[i] == 0) {
            // do math with tot
        }
        else {
            int combos;
            combos = dfs(i);
            // do math with combos and dfs
        }
    }




    return 0;
}
// You need to just AC more

/*
0 1
1 combo

0 1 1
2 combo

0 0 1
3 combo

0 1 1 1
6 combo

0 0 1 1
8 combo
structure:
3   4
 \ /
  1    2
c:2    1
n:3    1



0 0 0 | 0 0
3,6     2,2
= 120 combos

0 0 | 0 0
2,2   2,2
= 24 combos

0 0 0 | 0
3,6     1,1
= 24 combos

0 0 | 0
2,2   1,1
= 6 combos

0  |  0
1,1  1,1
= 2 combos

{num nodes, num combos}


factorial dp -> i*dp[i-1], dp[0] = 0, dp[1] = 1
(Num nodes1 + num nodes2) * combos



For trees:
Recusion from the root, each leaf returns 1
 
*/