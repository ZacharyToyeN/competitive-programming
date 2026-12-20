// https://dmoj.ca/problem/ccc26s2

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
const int MN = 5e5+5;
const int MOD = 1e9 + 7;

int arr[MN];
bool ans[MN];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int n, l, q;
    cin >> n >> l >> q;
    for(int i = 0; i < l; i++) {
        int a, b;
        cin >> a >> b;
        a--;
        arr[max(a-b,0)]++;
        arr[min(a+b+1,n+1)]--;
    }
    int cnt = 0;
    for(int i = 0; i < n; i++) {
        cnt+=arr[i];
        if(cnt) ans[i] = true;
    }

    for(int i = 0; i < q; i++) {
        int a;
        cin >> a;
        a--;
        if(ans[a]) cout << "Y\n";
        else cout << "N\n";
    }

    return 0;
}
// You need to just AC more