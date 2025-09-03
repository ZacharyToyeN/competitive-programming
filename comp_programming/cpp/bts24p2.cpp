// I'm gonna drop my rating so far
// https://dmoj.ca/problem/bts24p2

// Obersvation: You can go in a circle so difference array would work??? but make it circle
// This is because its non-descending

#include <bits/stdc++.h>
#define ll long long
#define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 1e6 + 4;
const int MOD = 1e9 + 7;

int p[MN], m[MN];
int diff[MN];

int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, M; // M students, N questions
    cin >> N >> M;
    for(int i = 0; i < N; i++) cin >> p[i];
    for(int i = 0; i < N; i++) cin >> m[i];
    int place = 0;
    for(int i = 0; i < N; i++) {
        diff[place] += p[i];
        if(m[i] + place <= M) {
            diff[place + m[i]] += -p[i];
            place = (place + m[i]) % (M+1);
        }
        else {
            diff[M] += -p[i];
            diff[0] += p[i];
            place = (place + m[i]) - M;
            diff[place] += -p[i];
        }
    }

    int tot = 0;
    for(int i = 0; i < M; i++) {
        tot += diff[i];
        cout << tot;
        if(i != M-1) cout << " ";
        else cout << endl;
    }

    return 0;
}

/*
5 6
1 2 2 7 8
3 1 4 1 5

0 0 0 0 0 0
1 1 1 0 0 0
1 1 1 2 0 0
3 3 1 2 2 2
3 3 8 2 2 2
11 11 8 10 10 10



3 2
1 1 1
3 2 2


2 5
2 1
5 1

*/