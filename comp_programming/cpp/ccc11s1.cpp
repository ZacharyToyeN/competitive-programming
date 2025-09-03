// https://dmoj.ca/problem/ccc11s1

// Warm up a bit ig
// I can't read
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
    int N, s = 0, t = 0;
    string str;
    cin >> N;
    for(int i = 0; i <= N; i++) {
        getline(cin, str);
        for(char c: str) {
            if(c == 't' || c == 'T') t++;
            if(c == 's' || c == 'S') s++;
        }
    }
    if(t > s) cout << "English" << endl;
    else cout << "French" << endl;

    return 0;
}
// You need to just AC more
