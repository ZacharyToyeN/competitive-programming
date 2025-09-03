//https://codeforces.com/contest/1798/problem/0
// reading is really hard
// I'm stupid

#include <bits/stdc++.h>
#define ll long long
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 100 + 1;

int arrA[MN], arrB[MN];

int main () {
    cin.sync_with_stdio(0); cin.tie(0);
    int t;
    cin >> t;
    for (int z = 0; z < t; z++) {
        int n, highestA = 0, idxA = 0, highestB = 0, idxB = 0;
        cin >> n;
        for (int i = 0; i < n; i++) {
            cin >> arrA[i];
            if (arrA[i] > highestA) {
                idxA = i;
                highestA = arrA[i];
            }
        }
        for (int i = 0; i < n; i++) {
            cin >> arrB[i];
            if (arrB[i] > highestB) {
                idxB = i;
                highestB = arrB[i];
            }
        }
        if ((highestA > highestB && idxA != n-1) || (highestA < highestB && idxB != n-1) || (highestA == highestB && (idxB != n-1 && idxA != n-1))) { // highest number is not at the last idx
            cout << "No\n";
            continue;
        }

        int maxA = arrA[n-1]; // fix the end, then try swaping every element
        int maxB = arrB[n-1]; // bruh n-1 not n
        bool failure = false; // failureeeeeee
        for(int i = 0; i < n; i++){
            if (arrA[i] > maxA) { // greater so tried swapping
                if (arrB[i] > maxA || arrA[i] > maxB){ // can't swap
                    failure = true;
                    break;
                }
            }
            else if (arrB[i] > maxB) { // see if the arrB is too big
                if (arrA[i] > maxB || arrB[i] > maxA) {
                    failure = true;
                    break;
                }
            }
        }
        if (failure) cout << "No\n";
        else cout << "Yes\n";


    }

    return 0;
}