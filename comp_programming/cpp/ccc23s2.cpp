// https://dmoj.ca/problem/ccc23s2
// My failures
// A break from segtree
#include <bits/stdc++.h>
#define FOR(i, a, b) for(int i = (a); i < (b); i++) // stealing code from Balint
#define FORR(i, a, b) for(int i = (a); i > (b); i--) // free macros, wait it's like python syntax | for i in range(a, b) | kinda

const int INF = 0x3f3f3f3f;
using namespace std;
const int MN = 5e3 + 5;
int arr[MN] = {};
int sym[MN] = {};
int main () {
    cin.sync_with_stdio(0); cin.tie(0); // freedom from scanf
    FOR(i, 1, MN) sym[i] = INF; // 0 edge case
    int n;
    cin >> n;
    FOR(i, 0, n) {
        cin >> arr[i];
    }
    FOR(i, 0, n) { // for every point
        int oddTotal = 0;
        int evenTotal = arr[i];
        if (i != n-1) {
            evenTotal = abs(evenTotal - arr[i+1]);
            if (evenTotal < sym[2]) sym[2] = evenTotal; // edge case
        }
        FOR(j, 1, n) { // iterate out
            if ((i - j) >= 0 && (i + j) < n) { // in range
                oddTotal += abs(arr[i-j] - arr[i+j]);
                if (oddTotal < sym[j*2+1]){
                     sym[j*2+1] = oddTotal;} // odd
            }
            if (i - j >= 0 && i + j + 1 < n) {
                evenTotal += abs(arr[i-j] - arr[i+j+1]);
                if (evenTotal < sym[j*2+2]) sym[j*2+2] = evenTotal; // even
            }
        }
    }
    cout << 0 << " "; // always 0
    for (int i = 2; i <= n; i++ ) {
        cout << sym[i] << " ";
        // if (i != n){
        //     cout << " ";
        // }
    }
    cout << "\n";

    return 0;
}