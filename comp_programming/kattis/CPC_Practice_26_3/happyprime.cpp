// https://open.kattis.com/contests/wz4oxz/problems/happyprime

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
const int MN = 10000+5;
const int MOD = 1e9 + 7;

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int n;
    int p[10007];
    for(int i = 2; i < MN; i++) p[i]=1;
    for(int i = 2; i*i <= MN;i++) {
        if(p[i]) {
            for(int j = 2*i; j < MN; j+=i) p[j]=0;
        }
    }
    cin >> n;
    for(int _ = 0; _ < n; _++) {
        int a, b;
        cin >> a >> b;
        unordered_set<int> se= {};
        int cur = b;
        while(cur != 1) {
            // cout << cur << " a " << a << endl;
            string s = to_string(cur);
            int nxt = 0;
            for(char c: s) {
                nxt += (c-'0')*(c-'0');
            }
            // cout << "next " << nxt << endl;
            cur=nxt;
            if(se.count(nxt)) break;
            se.insert(nxt);
            
        }
        // cout << "b " << b << " " << (p[b]) << endl;
        cout << a << " " << b << " ";
        if(cur == 1 && p[b]) cout << "YES" << endl;
        else cout << "NO" << endl;
    }

    return 0;
}
// You need to just AC more