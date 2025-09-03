// https://dmoj.ca/problem/dmopc23c1p4
// It's a tree
// subtask 2 seems doable?

// If there are 2 odd branches for sub2, then you can start at 1 and end at 1 while walking every other branch
// the maximum number of times which is n for even numbers and n - 1 for odd numbers?

// Long long?
// if not IDK
#include <bits/stdc++.h>
#define ll long long
#define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 0;

int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, a, b, c, tot = 0;
    int oddsFound = 0;
    cin >> N;
    for(int i = 0; i < N - 1; i++) {
        cin >> a >> b >> c;
        tot += c;
        if(c % 2 == 1) {
            oddsFound++; // random number greater than 2
            tot--;
        }
    }
    if (oddsFound) tot += min(oddsFound, (int)2); // end walk on a dead end for +1 length
    cout << tot << endl;
    return 0;
}
// You need to just AC more (this is now free motivation)

/*
7
1 2 3
1 3 1
1 4 2
1 5 3
1 6 1
1 7 1
*/