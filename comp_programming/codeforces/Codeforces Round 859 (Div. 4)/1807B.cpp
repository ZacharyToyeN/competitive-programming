// https://codeforces.com/contest/1807/problem/B
// Me when over thinking it
#include <bits/stdc++.h>
#define ll long long
using namespace std;

const int INF = 0x3f3f3f3f;

int main () {
    cin.sync_with_stdio(0); cin.tie(0);
    int T;
    cin >> T;
    for (int z = 0; z < T; z++) {
        int n;
        cin >> n;
        int odds = 0, evens = 0, temp;
        for(int i = 0; i < n; i++) {
            cin >> temp;
            if (temp % 2 == 0) {
                evens += temp;
            }
            else {
                odds += temp;
            }
        }
        if (evens > odds) cout << "YES\n";
        else cout << "NO\n";
    }
    return 0;
}