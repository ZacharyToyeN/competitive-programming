// https://dmoj.ca/problem/dmopc20c1p3
// "Counting is hard", couldn't agree more

// prefix from both ends

#include <bits/stdc++.h>
// #define ll long long
#define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const int INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 5e5 + 5;

int prefix[MN], suffix[MN], unnice[MN]; // unnice for Not nice array, yes I'm great at naming things . . .

int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N;
    cin >> N;
    for (int i = 0; i < N; i++) {
        cin >> unnice[i];
    }
    // prefix[0] and suffix[0] are 0 because they are the maxs
    int curf = unnice[0], curb = unnice[N - 1]; // current forward and current_backwards
    for (int i = 1; i < N; i++) {
        prefix[i] = prefix[i - 1];
        if (curf > unnice[i]) prefix[i] += curf - unnice[i]; // increase to be equal with last term
        else curf = unnice[i]; // new higher term
        // cout << "current forwards is " << curf << endl;
    }
    for (int i = N-2; i >= 0; i--){ // backwards prefix stuff
        suffix[i] = suffix[i + 1];
        if (curb > unnice[i]) suffix[i] += abs(unnice[i] - curb);
        else curb = unnice[i];
        // cout << "current backwards " << curb << endl;
    }
    int ans = INFL;
    for (int i = 0; i < N; i++) {
        // cout << "Prefix " << prefix[i] << " Suffix " << suffix[i] << endl;
        if (prefix[i] + suffix[i] < ans) ans = prefix[i] + suffix[i];
    }
    cout << ans << endl;
    return 0;
}
// You need to just AC more (this is now free motivation)
/*
10
-6 8 6 -1 3 -8 -6 -2 5 -2
*/