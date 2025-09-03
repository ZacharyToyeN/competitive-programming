// https://codeforces.com/contest/1807/problem/E
// binary search? + prefix sum array?

#include <bits/stdc++.h>
#define ll long long
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 2e5 + 5;
int stones[MN];
int prefix[MN];
int main () {
    cin.sync_with_stdio(0); cin.tie(0);
    int T;
    cin >> T;
    for (int z = 0; z < T; z++) {
        for (int i = 0; i < MN; i++) { // clear arrays
            stones[i] = 0;
            prefix[i] = 0;
        }

        int m;
        cin >> m;
        int l = 0, r = m;
        for (int i = 0; i < m; i ++){
            cin >> stones[i];
            prefix[i] += stones[i];
            if (i != 0) prefix[i] += prefix[i-1]; // setup prefix array
        }
        cout << endl;
        while (r - l > 1) {
            int mid = (l + r) / 2;
            if (mid - l) {
                cout << "? " << (mid - l);
                for (int i = l; i < mid; i++) cout << " " << i + 1;
                cout << '\n' << flush;
                int ans;
                cin >> ans;
                if (ans == (prefix[mid-1] - prefix[l - 1])) { // check for unbalance
                    l = mid ;
                }
                else {
                    r = mid;
                }
            }
            else if (r - mid) {
                cout << "? " << (r - mid);
                for (int i = mid; i < r; i++) cout << " " << i + 1;
                cout << '\n' << flush;
                int ans;
                cin >> ans;
                if (ans == (prefix[r - 1] - prefix[mid - 1])) { // check for unbalance
                    r = mid;
                }
                else {
                    l = mid;
                }
            }
            else break;
        }
        cout << "! " << r << "\n" << flush;
    }
    return 0;
}