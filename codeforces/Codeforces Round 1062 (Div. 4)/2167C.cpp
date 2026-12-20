// https://codeforces.com/contest/2167/problem/C
// if there is just one of the other then you can permute? 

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
int arr[MN];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int T;
    cin >> T;
    for(int t = 0; t < T; t++) {
        int n, odd =0, even = 0;
        cin >> n;
        for(int i = 0; i < n; i++) {
            cin >> arr[i];
            if(arr[i]%2==0) even=1;
            else odd=1;
        }
        if(even && odd) sort(arr, arr+n);
        for(int i=0; i < n; i++) cout << arr[i] << " ";
        cout << endl;

    }

    return 0;
}
// You need to just AC more

// Is it possible to permute with 1 of diff parity? yes for 3
// 1 2 3
// 2 1 3
// 3 1 2
// 3 2 1
// 2 3 1
// 1 3 2

// 1 2 3 5
// 1 5 3 2
// 2 5 3 1
// 5 2 3 1
// 5 3 2 1