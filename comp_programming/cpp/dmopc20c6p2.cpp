// https://dmoj.ca/problem/dmopc20c6p2
// presentation error  【・_・?】

// 1s -> right ONLY
// 0s <- left ONLY
// imagine if A, B could be {R, 1 < A < 1e9}

#include <bits/stdc++.h>
using namespace std;

#define ll long long
int INF = 0x3f3f3f3f;
const int MN = 5e5 + 5;

int arrA[MN], arrB[MN];
pair<int, int> moves[MN];
int main () {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, aCnt = 0, bCnt = 0, aOne = 0, bOne = 0;
    bool possible = true;
    cin >> N;
    for (int i = 0; i < N; i ++) cin >> arrA[i];
    for (int i = 0; i < N; i ++) cin >> arrB[i];
    for (int i = 0; i < N; i ++) { // check if
        if (arrB[i] == 1) {
            bCnt++;
            bOne++;
        }
        if (arrA[i] == 1) {
            aCnt++;
            aOne++;
            if (bCnt > aCnt) possible = false; // ones move left, if there are too many ones on the B then A then it's not possible
        }
    }
    if (bOne != aOne) possible = false;
    if (possible == false) {
        cout << -1 << "\n";
        return 0;
    }
    // O(N) somehow ?
    aCnt = 0, bCnt = 0; // count the number of consecutive 0s
    int ai = 0, bi = 0, numMoves = 0, lastI = 0; // array As index, array Bs index, lastI = last first index that was swapped
    bool switchblade = false;
    while (bi <= N) { // Is this not O(2N) because iterating down A and B? B going ahead and A catching up.
        if (arrB[bi] == 0){ // Always makes the biggest moves in theory and should work if I have the right idea
            if (switchblade == true) {
                ai = lastI;
                // contested . . .
                // Check if they are already equal
                while (aCnt != bCnt) { // needs same number of 0s
                    if (arrA[ai] == 0) aCnt ++;
                    if (ai >= bi) arrA[ai] = 1; // needs more 0s
                    ai++;
                }
                moves[numMoves] = make_pair(lastI, ai);
                numMoves ++;
                switchblade = false;
                lastI = bi;
            }
            else {
                bi ++;
                bCnt ++;
            }
        }
        if (arrB[bi] == 1) { // found a one
            switchblade = true;
            bi ++;
        }
    }
    cout << numMoves << "\n";
    for(int i = 0; i < numMoves; i++) { // should work ?
        if (i == 0) cout << moves[i].first + 1 << " " << moves[i].second << "\n";
        else cout << moves[i].first << " " << moves[i].second << "\n";
    }

    return 0;
}


/*
This case is a pain
9
1 1 1 1 1 1 0 0 0
0 0 1 1 1 1 0 1 1

[0 0 1 1 1 1 1 1]0
 0 0 1 1 1 1 0 1 1

 0 0 1 1 1 1[0 1 1]
 0 0 1 1 1 1 0 1 1

extend the indexs until there are the same number of 0s in A[ai - bi] as bCnt
*/