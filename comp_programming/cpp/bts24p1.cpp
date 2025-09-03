// I'm gonna drop my rating so far
// https://dmoj.ca/problem/bts24p1

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 1e5 + 4;
const int MOD = 1e9 + 7;

int f[MN], a[MN], b[MN]; // b is backwards

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, M, K;
    cin >> N >> M >> K;
    for(int r = 0; r < N; r++) {
        // do it by row
        for(int i = 0; i < M; i++) {
            char c;
            cin >> c;

            a[i] = 0;
            if(i) a[i] = max(a[i-1]-1, 0);

            f[i] = 0;
            if(c == 'A') {
                f[i] = 1;
                a[i] = K+1;
            }
            if(c == 'B') f[i] = 2;
        }
        for(int i = M-1; i >= 0; i--) {
            b[i] = 0;
            if(i != M - 1) {
                b[i] = max(b[i+1]-1, 0);
            }
            if(f[i] == 2) b[i] = K+1;
        }

        // for(int i = 0; i < M; i++) {
        //     cout << b[i];
        // }
        
        for(int i = 0; i < M; i++) {
            if(!f[i]) {
                cout << ".";
            }
            else if(f[i] == 1) {
                if(b[i]) cout << "N";
                else cout << "Y";
            }
            else {
                if(a[i]) cout << "N";
                else cout << "Y";
            }
        }
        cout << endl;
    }


    return 0;
}
// You need to just AC more

/*
2 7 2
AAB..B.
AAABBBA

*/