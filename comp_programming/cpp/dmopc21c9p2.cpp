// https://dmoj.ca/problem/dmopc21c9p2
// string stuff

// better answer?
// collecting data sucks (>-<)
#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 1e6 + 5;

int T;
string a, b;

// ok i read the editorial
int recursion (int idx, int flag) {
    // cout << "string " << a << " idx " << idx << endl;
    if (idx >= a.length()) return idx;
    if (idx <= b.length()) {
        if (a[idx] == b[idx]) { // this is a problem
            // return idx; // something here
        }
    }
    // cout << "Testing " << a[idx] << " " << a[idx + 1] << endl;
    if (a[idx] == a[idx + 1] && a[idx] != 'z') {
        // cout << "Indxed " << endl;
        // I want it to remove  a[idx:idx+1] and insert str(chr(ord(a[idx])) + 1)
        char insertion = static_cast<char>(a[idx] + 1);
        string inserted = &insertion;
        a = a.substr(0, idx) + inserted + a.substr(idx + 2, a.length()-1);
        // cout << "Idx is " << idx << " length is " << a.length() << endl;
        if (idx != 0) recursion(idx - 1, 1); // might have solved a problem and now it can be merged farther up
        else recursion(0, 1);
        // and recursion on the idx itself incase it was the one moving
        // cout << "RECIRSION on " << idx << " " << idx << " " << a.length() << endl;
        if(idx < a.length()) recursion(idx, 1);
    }
    // If merging is not possible
    else if (flag == 0) {
        recursion(idx + 1, 0);
    }
    return idx;
}

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    cin >> T;
    for (int i = 0; i < T; i++) {
        cin >> a >> b;
        for (int i = 0; i < a.length(); i++) {
            if (a[i] != b[i]) recursion(i, 0);
        }
        if (a == b) cout << "YES" << endl;
        else cout << "NO" << endl;
    }
    return 0;
}
// You need to just AC more (this is now free motivation)
/*
3
caabdfgg efh
zz z
dmopc funcontest

1
caaaaaqqryxxccrpppp daszds 

1
ccccc ce

1
caaaaaqqryxxccroopnlkkmop daszds

// abcdefghijklmnopqrstuvwxyz
*/