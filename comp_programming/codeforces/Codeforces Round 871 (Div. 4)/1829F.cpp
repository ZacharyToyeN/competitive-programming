// https://codeforces.com/contest/1829/problem/F

// connectivity? get nodes that have a connection for > 1; then find the 2 values

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 200 + 5;
int connections[MN];

int main () {
    cin.sync_with_stdio(0); cin.tie(0);
    int t;
    cin >> t;
    for (int q = 0; q < t; q ++ ){
        for (int i = 0; i < MN; i++) connections[i] = 0; // reset connections
        int n, m, a, b, main = -1, side = -1, cntM = 0, cntS = 0;
        cin >> n >> m;
        for(int i = 0; i < m; i++) {
            cin >> a >> b;
            connections[a]++;
            connections[b]++;
        }
        for (int i = 0; i <= n; i++) { // = maybe because 1 < u, v <= N ?
            if (connections[i] != 1 && connections[i] != 0) {
                if (connections[i] == side) {
                    cntS++;
                }
                else if (connections[i] == main) {
                    cntM++;
                }
                else if (main == -1) {
                    main = connections[i];
                    cntM++;
                }
                else if (side == -1 ){
                    side = connections[i];
                    cntS++;
                }
            }
        }
        // cout << "Stuff " << main << " " << cntM << " " << side << " " << cntS << endl;
        if (cntM != 1) swap(main, side);
        if (main == -1 ) cout << side << " " << side - 1 << endl;
        else if (side == -1) cout << main << " " << main - 1 << endl;
        else cout << main << " " << side - 1 << endl;
    }
    return 0;
}

