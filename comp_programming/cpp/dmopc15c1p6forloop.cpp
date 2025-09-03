// solution tester for https://dmoj.ca/problem/dmopc15c1p6
// a for loop
// Just making sure that this isn't wrong for testing
#include <bits/stdc++.h>
using namespace std;
#define int long long
const int INF = 0x3f3f3f3f3f3f3f3f; // Balint said something about making a inf using a hex number, this one I think
const int MN = 131072;
int arr[MN];
int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int M, N, Q, qType;
    int l, r, x;
    cin >> M >> N >> Q;

    for (int i = 0; i < N; i++){ // scan in the array
        cin >> arr[i];
    }
    for (int z = 0; z < Q; z++) {

        // for (int j = 0; j < N; j ++ ) cout << arr[j] << " ";
        // cout << endl;

        cin >> qType;
        if (qType == 1){ // add range
            cin >> l >> r >> x;
            for (int i = l-1; i < r; i ++) {
                arr[i] += x;
            }
        }
        else if (qType == 2) { // query
            cin >> l >> r;
            int maxi = 0;
            for(int i = l-1; i < r; i++) maxi += arr[i];
            cout << maxi % M << "\n";
        }

    }

    return 0;
}