// https://dmoj.ca/problem/uhcc1p1
// I should solve every problem . . . (I'm not going to D: )

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 0;

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int X, Y, Z, L;
    cin >> X >> Y >> Z >> L;
    int p1 = 0, p2 = 0;
    while(1) {
        if(p1 < p2) {
            p1+=X;
        }
        else {
            p2+=Y;
            if(p2 >= L) {
                cout << 2 << endl;
                return 0;
            }
            p1+=Z;
        }
        if(p1 >= L) {
            cout << 1 << endl;
            return 0;
        }
    }

    return 0;
}
// You need to just AC more