// https://dmoj.ca/problem/othscc1p2
// I should solve every problem . . . (I'm not going to D: )
// round down lmao
#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 103;

int boom[MN];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N;
    cin >> N;
    for(int i = 0; i < N; i++) cin >> boom[i];
    sort(boom, boom + N);
    double tot = 0;
    for(int i = 0; i < N-1; i++) tot+=boom[i];
    tot /= N-1;
    cout << (int)tot << endl;

    return 0;
}
// You need to just AC more