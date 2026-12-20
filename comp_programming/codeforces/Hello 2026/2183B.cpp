// https://codeforces.com/contest/2183/problem/B
// feels wrong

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
const int MN = 2e5+2;
const int MOD = 1e9 + 7;
bool arr[MN];
int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N;
    cin >> N;
    for(int n = 0; n < N; n++) {
        int a, k, b;
        cin >> a >> k;
        for(int i = 0; i < a; i++) arr[i] = false;
        for(int i = 0; i < a; i++) {
            cin >> b;
            arr[b] = true;
        }
        int ans = 0;
        for(int i = 0; i < k-1; i++) {
            if(arr[i]) ans++;
            else break;
        }
        cout << ans << endl;
    }

    return 0;
}
// You need to just AC more