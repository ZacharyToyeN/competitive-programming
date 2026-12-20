// https://open.kattis.com/contests/cxybgo/problems/reachableroads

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


struct RollbackUF {
vi e; vector<pii> st;
RollbackUF(int n) : e(n, -1) {}
int size(int x) { return -e[find(x)]; }
int find(int x) { return e[x] < 0 ? x : find(e[x]); }
int time() { return sz(st); }
void rollback(int t) {
for (int i = time(); i --> t;)
e[st[i].first] = st[i].second;
st.resize(t);
}
bool join(int a, int b) {
a = find(a), b = find(b);
if (a == b) return false;
if (e[a] > e[b]) swap(a, b);
st.push_back({a, e[a]});
st.push_back({b, e[b]});
e[a] += e[b]; e[b] = a;
return true;
}
};

int main() {
    int t;
    cin >> t;
    for(int z = 0; z < t; z++) {
        int n, q;
        cin >> n >> q;
        RollbackUF solve(n);
        for(int i = 0; i < q; i++) {
            // cout << "yes"<<endl;
            int a, b;
            cin >> a >> b;
            solve.join(a, b);
        }
        set<int> s = {};
        for(int i = 0; i < n; i++) {
            s.insert(solve.find(i));
        }
        cout << s.size() -1 << endl;

    }

    return 0;
}
