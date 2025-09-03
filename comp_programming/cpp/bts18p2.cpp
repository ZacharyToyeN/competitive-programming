// https://dmoj.ca/problem/bts18p2


// segment trees are kinda ok now. . .
// so I'll just do a psa where I understand how to actually do the problem
// just use a psa for each letter
#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF =  0x3f3f3f3f;
// const int INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 1e6 + 3;

int psa[26][MN];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    string S;
    int Q;
    getline(cin, S); // woah, a new thing :D
    cin >> Q;
    for (int i = 0; i < S.length(); i++) { // start indexing at 1
        for (int j = 0; j < 26; j++) psa[j][i] = psa[j][i-1]; // last term
        if (S[i] == ' ') continue;
        psa[S[i] - 'a'][i]++;
        // cout << S[i-1] << " at " << i << endl;
        // cout << psa[S[i-1]-'a'][i] << endl;
    }
    for (int i = 0; i < 26; i++) psa[i][S.length()] = psa[i][S.length()-1];
    for (int i = 0; i < Q; i++) {
        int a, b;
        char temp;
        cin >> a >> b >> temp;
        if (a == 1) cout << psa[temp - 'a'][b-1] << endl;
        else cout << psa[temp - 'a'][b-1] - psa[temp - 'a'][a-2] << endl;
    }
    return 0;
}
// You need to just AC more (this is now free motivation)