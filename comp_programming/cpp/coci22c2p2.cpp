// https://dmoj.ca/problem/coci22c2p2
// binary decomp the one of the ints, and then do addition but like in the binary decomp way.
// Also optimize have the decomped int min(x, y)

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
    bool swap = false;
    long long x, y;
    cin >> x >> y;
    if(x < y) swap = true;
    string b = bitset<64>(y).to_string();
    if(swap) b = bitset<64>(x).to_string();
    // cout << b << endl;

    // if(b[63] == '1') {
    //     cout << "D C C" << endl;
    // }
    
    int last = 0;
    for(int i = 0; i <= 63; i++) {
        if(b[i] == '1') {
            last = i;
            break;
        }
    }
    // cout << "last " << last << endl;
    int t = 0;
    for(int i = 63; i >= last; i--) { // supe rscuffed
        if(b[i] == '1') {
            t++;
        }
        if(i != last) { 
            t++;
        }
    }
    cout << t << endl;

    for(int i = 63; i >= last; i--) {
        if(b[i] == '1') {
            if(!swap) cout << "A C C" << endl;
            else cout << "B C C" << endl;
        }
        if(i != last) { 
            if(!swap) cout << "A A A" << endl;
            else cout << "B B B" << endl;
        }
    }
    cout << "C" << endl;

    return 0;
}
// You need to just AC more