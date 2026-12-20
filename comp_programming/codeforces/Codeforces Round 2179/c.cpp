// https://codeforces.com/contest/2179/problem/C
// gotta be prime decomposition
// its not
// must be at least the lowest number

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
const int MN = 2e5+5;
const int MOD = 1e9 + 7;
int primes[] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53}; // prob only needs to be up to 29? since then multication of all is > 10^9?
int arr[MN];
int res[MN][17]; // if they all have the same result then ya its good

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int T;
    cin >> T;
    for(int t = 0; t < T; t++) {
        int n;
        cin >> n;
        for(int i = 0; i < n; i++) cin >> arr[i];
        sort(arr, arr +n);
        int ans = arr[0];
        if(n != 1) ans = max(arr[0], arr[1] - arr[0]);
        cout << ans << endl;
    }

    return 0;
}
// You need to just AC more