// https://dmoj.ca/problem/dmopc23c1p1
// I should practice construction. . .
// Is this easy or no?
// Can a peak be tied for largest? Let's attempt for yes?

// When it impossible to have K peaks as long as N >= K ???
// oh distinct integers from 1 to n^2 i can read

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 2e3;

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, K;
    cin >> N >> K;
    int cnt = K;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            if(i < K && i == j) {
                cout << (N*N) - j; // peak
            }
            else {
                cout << N*N - cnt; // not peak
                cnt++;
            }
            if(j != N - 1) cout << " ";
        }
        cout << endl;
    }

    return 0;
}
// You need to just AC more (this is now free motivation)