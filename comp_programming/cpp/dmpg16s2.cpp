// https://dmoj.ca/problem/dmpg16s2

// Starting from scratch again
// similar to the binary decomp?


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
    int N, D, K;
    cin >> N >> K >> D;
    int tot = 0;
    if(N == 0) { // could be a problem taking log(0) ?
        cout << 0 << endl;
        return 0;
    }
    int s = min((int)(log(N)/log(K)), D); // The largest factor that fits, or the last day
    // cout << "s is: " << s << endl;
    while(N) {
        tot += N/pow(K,s); // Use as much of the largest factor as possible
        N %= (int)pow(K,s); // reduce
        s--; // then use the next factor
    }
    cout << tot << endl;

    return 0;
}
// You need to just AC more

// What is wrong?
/*
D = 1 is wrong somehow
so
possiblities
[] - int overflow?? I hope not? it should be find cause no 1000^1000, just k^s < 10^18
[X] - N < K problem?
[X] - N = K problem?
[?] - N = 0 problem?
[] - N > K problem? prob not

is it log(0) ??????
*/