// https://dmoj.ca/problem/othscc1p3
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
const int MN = 1e6 + 5;

int bomb[MN];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, D;
    cin >> N >> D;
    for(int i = 0; i < N; i++) cin >> bomb[i];

    int chainL = 1;
    int longestChain = 1;
    int numChain = 1;
    for(int i = 1; i < N; i++) {
        if(abs(bomb[i] - bomb[i-1]) <= D) chainL++;
        else {
            chainL = 1;
            numChain++;
        }
        longestChain = max(longestChain, chainL);
    }

    cout << numChain << endl;
    cout << longestChain << endl;

}
// You need to just AC more