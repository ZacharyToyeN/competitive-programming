// https://cses.fi/problemset/task/1753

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
const int MN = 1e6+5;
const int MOD = 1e9 + 7;

int lp[MN];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    string n, m;
    cin >> n >> m;
    int j = 0, t = 0;
    for(int i = 0; i < n.length(); i++) {
        if(n[i] == m[j]) {
            j++;
            lp[i] = j;
        }
        else {
            while(j > 0 && n[i] != m[j]) {
                j = lp[j-1];
            }
        }
        
        
    }
    


    for(int i = 1; i < n.length(); i++) {
        j = lp[i-1];
        cout << "i: " << i << endl;
        
        if(n[i] == m[j]) j++;
        if(j == m.length()) t++;
        lp[i] = j;
    }
    if(n.substr(0, m.length()) == m) t++;
    cout << n.substr(0, m.length()) << endl;
    for(int i = 0; i < n.length(); i++) cout << lp[i] << " ";
    // cout << endl;

    cout << t << endl;
    return 0;
}
// You need to just AC more