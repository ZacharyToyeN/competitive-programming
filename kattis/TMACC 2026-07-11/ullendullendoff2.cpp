// https://open.kattis.com/contests/noxcem/problems/ullendullendoff2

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
const int MN = 21;
const int MOD = 1e9 + 7;

string arr[MN];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int n;
    cin >> n;
    for(int i = 0; i < n; i++) cin >> arr[i];
    int l = min(((13%n)!=0) ? 13%n-1 : 12, n-1);
    // cout << l << "ya"<<endl;
    swap(arr[l], arr[0]);
    for(int i = 0; i < n; i++) cout << arr[i] << endl;

    return 0;
}
// You need to just AC more