// https://codeforces.com/contest/2178/problem/B
// wow so much redundant information
// ends must be s, then greedy (max gap of sus, since no other chars so a u MUST have an s on either side not whatever largest constraint is given)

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
const int MN = 2e5+4;
const int MOD = 1e9 + 7;
int arr[MN];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N;
    cin >> N;
    for(int n = 0; n < N; n++) {
        string s;
        cin >> s;
        int ss = 0, tot = 0;
        if(s[s.length()-1] != 's') {
            tot++;
            s[s.length()-1]='s';
        }
        if(s[0] != 's') {
            tot++;
            s[0]='s';
        }

        for(int i = 1; i < s.length()-1; i++) {
            if(s[i] == 'u') {
                if(s[i-1] != 's') { // should never happen?
                    s[i-1] = 's';
                    tot++;
                }
                if(s[i+1] != 's') {
                    s[i+1] = 's';
                    tot++;
                }
            }
        }
        cout << tot << endl;

    }
    return 0;
}
// You need to just AC more