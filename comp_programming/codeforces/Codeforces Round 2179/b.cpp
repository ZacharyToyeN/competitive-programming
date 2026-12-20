//

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MOVES[4][2] = {{0,1},{0,-1},{1,0},{-1,0}};
const int MN = 2e5+3;
const int MOD = 1e9 + 7;

int arr[MN];
int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int n;
    cin >> n;
    for(int _ = 0; _ < n; _++) {
        int a;
        cin >> a;
        for (int p = 0; p < a; p++) cin >> arr[p];
        int norm = 0;
        for (int i = 0; i < a-1; i++) norm += abs(arr[i] - arr[i+1]);
        int b = norm;
        // cout << "norm" << norm << "\n";
        for (int i = 0; i < a; i++) {
            int c = norm;
            if (i) c -= abs(arr[i] - arr[i-1]);
            if (i != a-1) c -= abs(arr[i] - arr[i+1]);
            if (i!=0 && i != a-1) c += abs(arr[i-1] - arr[i+1]);
            // cout << "c: " << c << "\n:";
            b = min(b, c);
        }
        cout << b << endl;
    }

    return 0;
}
// You need to just AC more