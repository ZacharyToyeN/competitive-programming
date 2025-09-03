// https://dmoj.ca/problem/dmopc14c2p4

#include <bits/stdc++.h>
using namespace std;

const int MN = 1e6 + 4;

int arr[MN]; // 1 idx
int psa[MN];

int main() {
    cin.sync_with_stdio(0);
    cin.tie(0);

    int N, Q, l, r;
    cin >> N;

    for(int i = 1; i <= N; i++) {
        cin >> arr[i];
        psa[i] = psa[i - 1] + arr[i];
    }
    cin >> Q;
    for(int i = 0; i < Q; i++) {
        cin >> l >> r;
        cout << psa[r + 1] - psa[l] << endl;
    }
    return 0;
}