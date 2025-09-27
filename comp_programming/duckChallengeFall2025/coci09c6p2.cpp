// https://dmoj.ca/problem/coci09c6p2

#include <bits/stdc++.h>
using namespace std;
const int MN = 11;
int dmg[11], res[11];

int main() {
    int n, s, r;
    cin >> n >> s >> r;
    for(int i = 0; i < s; i++){
        int a; cin >> a;
        dmg[a] = 1;
    }
    for(int i = 0; i < r; i++){
        int a; cin >> a;
        if(dmg[a]) dmg[a] = 0;
        else res[a] = 1;
    }
    int t = 0;
    for(int i = 1; i <= n; i++) {
        if (dmg[i]) {
            if(res[i-1]) {
                res[i-1] = 0;
            }
            else if(res[i+1]) {
                res[i+1] = 0;
            }
            else {
                t++;
            }
        }
    }
    cout << t << '\n';
    return 0;
}
// You need to just AC more