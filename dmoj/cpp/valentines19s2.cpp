// https://dmoj.ca/problem/valentines19s2
// My brain hasn't been working for the pass week. . .

// only parity matters
#include <iostream>
#include <unordered_map>
using namespace std;
typedef long long ll;
const int MN = 1e5 + 3;
int row[MN], col[MN];
unordered_map<ll, int> same;

int32_t main() {
    cin.sync_with_stdio(0);
    cin.tie(0);
    int N, Q;
    cin >> N >> Q;
    for (int i = 0; i < Q; i++) {
        int qtype, a, b;
        cin >> qtype >> a >> b;
        if(qtype == 1) {
            row[a] ^= 1;
            col[b] ^= 1;
            same[(ll)a*MN+b] += 1; // because otherwise it stays the same
        }
        else {
            cout << (row[a] + col[b] + same[(ll)a*MN+b]) % 2 << endl;
        }
    }
    return 0;
}