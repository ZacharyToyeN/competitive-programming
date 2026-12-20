// https://codeforces.com/contest/2183/problem/A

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

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N;
    cin >> N;
    for(int i = 0; i < N; i++) {
        int a;
        bool alice = false;
        cin >> a;
        for(int j = 0; j < a; j++) {
            int b;
            cin >> b;
            if((j==0 || j==a-1) && b==1) alice = true;
        }
        if(alice) cout << "Alice" << endl;
        else cout << "Bob" << endl;
    }

    return 0;
}
// You need to just AC more