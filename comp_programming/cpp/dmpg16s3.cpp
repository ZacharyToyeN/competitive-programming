// https://dmoj.ca/problem/dmpg16s3

// Starting from scratch again. . . .
// just check how many people can take the rocket, then try to split into 2 equal groups
// I'm so stupid

#include <bits/stdc++.h>
#define ll long long
#define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 1e5 + 5;

bool good[MN];

int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, M, R, a;
    cin >> N >> R >> M;
    for(int i = 0; i < R; i++) {
        cin >> a;
        good[a] = true;
    }
    int rocket = 0;
    for(int i = 0; i < M; i++) {
        cin >> a;
        if(good[a]) rocket++;
    }

    int tot = 0;
    if(rocket >= (int)(M/2)) { // The time for each bus is 1+2+3+4+. ... +N if there are N people on it
        int ppl = M/2;
        tot += ppl*(ppl+1)/2;
        tot += (M-ppl) * (M-ppl+1)/2;
    }
    else { // not enough ppl to put half on the rocket
        tot += rocket*(rocket+1)/2;
        tot += (M-rocket)*(M-rocket+1)/2;
    }

    cout << tot << endl;
    return 0;
}
// You need to just AC more