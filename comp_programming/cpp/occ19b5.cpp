// https://dmoj.ca/problem/occ19b5
// oops i forgor you can not buy out and just hold money
// I CANT READ
#include <bits/stdc++.h>
#define ll long long
#define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MOVES[4][2] = {{0,1},{0,-1},{1,0},{-1,0}};
const int MN = 1e5+4;
const int MOD = 1e9 + 7;
int arr[MN];

int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int x, y, z, n;
    cin >> x >> y >> z >> n;
    for(int i = 0; i < n; i++) cin >> arr[i];
    sort(arr, arr+n);
    int i = 0;
    while(floor(x/(n+1)) * (i+1) * y + z < floor(x/(n-1+1)) * (i+1) * y + z-arr[i] && z-arr[i] >= 0 && n != 0) {
        z-=arr[i];
        i++;
        n--;
        // cout << i <<  " "  << z << " "  << n<< endl;
    }
    cout << floor(x/(n+1)) * (i+1) * y + z<< endl;

    return 0;
}
// You need to just AC more

/*
10 1 1 4
0 0 0 2

*/