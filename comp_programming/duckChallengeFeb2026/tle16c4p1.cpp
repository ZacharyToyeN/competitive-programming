// https://dmoj.ca/problem/tle16c4p1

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
const int MN = 1e5+4;
const int MOD = 1e9 + 7;
int arr[MN];
int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N;
    cin >> N;
    for(int i = 0; i < N; i++) cin >> arr[i];
    sort(arr, arr+N);
    int s = arr[0], t = 1;
    for(int i = 1; i < N; i++) {
        if(arr[i] >= s) {
            t++;
            s += arr[i];
        }
    }
    cout << t << endl;

    return 0;
}
// You need to just AC more