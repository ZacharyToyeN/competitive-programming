// https://codeforces.com/contest/2179/problem/D
// nvm for n=4, 16 7 4 12 ...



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
const int MN = 0;
const int MOD = 1e9 + 7;
bool arr[65536+1];
bool bitset[17];
int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int T;
    cin >> T;
    for(int t = 0; t < T; t++) {
        int n;
        cin >> n;
        int ctr = n;
        while(ctr != 0) {
            cout << pow(2, ctr) - 1 << " ";
            arr[(int)(pow(2, ctr) - 1)] = 1;
            for(int i = 1; i < (pow(2, n-ctr-1)); i++) {
                int a = i << (ctr+1);
                // cout << "A" << a << "endl" << endl;
                arr[(int)(pow(2, ctr) - 1+a)] = 1;
                cout << (pow(2, ctr) - 1+a) << " ";
            }
            ctr--;
        }
        for(int i = 0; i < pow(2, n) - 1; i++) {
            if(!arr[i]) cout << i << " ";
        }
        cout << endl;
    }

    return 0;
}
// You need to just AC more