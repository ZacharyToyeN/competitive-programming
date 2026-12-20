// https://open.kattis.com/contests/eeqpbg/problems/knotknowledge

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
const int MN = 500;
const int MOD = 1e9 + 7;

int arr[MN], arr2[MN];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N;
    cin >> N;
    for(int i = 0; i < N; i++) cin >> arr[i];
    for(int i = 0; i < N-1; i++) cin >> arr2[i];
    for(int i = 0; i < N; i++) {
        bool good = false;
        for(int j = 0; j < N-1; j++) {
            if(arr[i] == arr2[j]) good = true;
        }
        if(!good) cout << arr[i] << endl;
    }
    

    return 0;
}
// You need to just AC more