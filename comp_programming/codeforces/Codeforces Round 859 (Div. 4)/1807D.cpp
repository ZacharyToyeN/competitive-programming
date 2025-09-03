// https://codeforces.com/contest/1807/problem/D
// reduce all down to 0 for even 1 for odd
// sqrt decomp ? I'm not writing a segtree
// PREFIX ARRAY !!
// 504 Gateway Time-out kittenx

#include <bits/stdc++.h>
#define ll long long
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 2e5+5;
int arr[MN], prefixArr[MN];
int main () {
    cin.sync_with_stdio(0); cin.tie(0);
    int T;
    cin >> T;
    for (int z = 0; z < T; z++) { // forgot z = 0
        for (int i = 0; i < MN; i ++) { // :(
            arr[i] = 0;
            prefixArr[i] = 0;
        }
        int N, Q, temp, tot;
        cin >> N >> Q;
        for (int i = 1; i <= N; i++) { // indexing starts at 1
            cin >> temp;
            arr[i] = temp % 2;
            prefixArr[i] = arr[i];
            tot += temp % 2;
        }
        for (int i = 1; i < N+3; i ++) {
            prefixArr[i] += prefixArr[i-1];
        }
        for(int i = 0; i < Q; i++) {
            int l, r, k, rmed;
            cin >> l >> r >> k;
            l--;
            k = ((k % 2) * (r-l)) % 2; // even or odd (0/1)
            int leftSide = 0;
            if (l > 0) leftSide = prefixArr[l];
            rmed = (prefixArr[r] - leftSide) % 2; // even or odd

            if ((tot - rmed + k) % 2 == 0) cout << "NO\n";
            else cout << "YES\n";
        }
    }
    return 0;
}