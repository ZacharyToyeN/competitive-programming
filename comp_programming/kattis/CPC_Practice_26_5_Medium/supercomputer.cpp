// https://open.kattis.com/contests/cxybgo/problems/supercomputer

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;

using vi = vector<int>;
using pii = pair<int, int>;
#define rep(i, a, b) for(int i = (a); i < (b); ++i)
#define all(x) begin(x), end(x)
#define sz(x) (int)(x).size()

const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MOVES[4][2] = {{0,1},{0,-1},{1,0},{-1,0}};
const int MN = 0;
const int MOD = 1e9 + 7;

struct Tree {
typedef int T;
static constexpr T unit = 0;
T f(T a, T b) { return a+b; } // (any associative fn)
    vector<T> s; int n;
    Tree(int n = 0, T def = unit) : s(2*n, def), n(n) {}
    void update(int pos, T val) {
        for (s[pos += n] = val; pos /= 2;)
        s[pos] = f(s[pos * 2], s[pos * 2 + 1]);
    }
    T query(int b, int e) { // query [ b , e)
        T ra = unit, rb = unit;
        for (b += n, e += n; b < e; b /= 2, e /= 2) {
            if (b % 2) ra = f(ra, s[b++]);
            if (e % 2) rb = f(s[--e], rb);
        }
        return f(ra, rb);
    }
};

int arr[1000003];
int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int n, q;
    
    cin >> n >> q;
    Tree t(n);
    for(int i = 0; i < q; i++) {
        char qt;
        int l, r;
        cin >> qt >> l;
        l--;
        if(qt == 'F') {
            arr[l] ^= 1;
            t.update(l, arr[l]);
            // cout << "arr[" << l << "] " << arr[l] << endl;
            // cout << "now" << t.query(l, l+1) << endl;
        }
        else {
            cin >> r;
            // cout << "l " << l << " " << r << endl;
            cout << t.query(l, r) << endl;
        }
    }

    return 0;
}
// You need to just AC more

/*

6 7
F 3
C 2 5
F 1
F 4
F 5
C 2 5
C 1 7

*/