// https://dmoj.ca/problem/othscc1p4
// I should solve every problem . . . (I'm not going to D: )
// Clean

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 1e6 +6;

int robot[MN];
int prefix[MN], suffix[MN];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, S, T;
    cin >> N >> S >> T;

    for(int i = 0; i < N; i++) cin >> robot[i];

    prefix[0]= robot[0];
    suffix[N-1] = robot[N-1];

    for(int i = 1; i <= N; i++) prefix[i] = prefix[i-1] + robot[i]; // 0 based indexing
    for(int i = N-2; i >= 0; i--) suffix[i] = suffix[i+1] + robot[i]; // 0 based indexing

    // Annoying edge case
    if(S * T >= N) {
        cout << prefix[N] << endl;
        return 0;
    }
    int best = 0;
    for(int i = 0; i <= T; i++) {
        best = max(best, prefix[(i*S)-1] + suffix[N-T*S+i*S]);
        // cout << prefix[(i*S)-1] << " + " << suffix[N-T*S+i*S] << endl;
    }
    cout << best << endl;

    return 0;
}
// You need to just AC more
/*
11 2 3
10 1 3 1 190 9 9 8 9 3 3

*/