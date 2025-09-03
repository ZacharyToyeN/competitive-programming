// https://dmoj.ca/problem/dmopc15c6p3

// looks like line sweep, well it works for the first part
// "What kind of family consumes 4 * 1e10 potatoes in a season?"
// the comment section is asking the real questions

// # potatoes in the row is the only important thing
// so sweep down wards with updates

// not being smart rn
#include <bits/stdc++.h>
#define ll long long
#define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 2e5 + 13;

int potato[MN], prepotato[MN];
int destruction[MN];

int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int M, N, K;
    cin >> N >> M >> K;
    for (int i = 0; i < M; i++) {
        int a, b;
        cin >> a >> b;
        a--; // indexing at 1
        destruction[a]--;
        destruction[b]++; // double inclusive
    }
    int running = 0;
    for (int i = 0; i < N; i++) { // for all rows
        running += destruction[i];
        potato[i] = M + running;
    }
    prepotato[1] = potato[0];
    for (int i = 2; i < N+1; i++) prepotato[i] = prepotato[i - 1] + potato[i-1];
    int fast = 1, slow = 0, lowest = INF;
    while (slow <= N) {
        while (prepotato[fast] - prepotato[slow] <= K && fast <= N) {
            fast++;
            // cout <<"slow " << slow << " fast " << fast << " is  "<< prepotato[fast] - prepotato[slow]  << endl;
            if (fast - slow < lowest && prepotato[fast] - prepotato[slow] >= K) lowest = fast - slow;
        }
        if (fast > N) break;
        slow++;
        if (fast - slow < lowest && prepotato[fast] - prepotato[slow] >= K) lowest = fast - slow;
    }
    if (lowest == INF) cout << "-1" << endl;
    else cout << lowest << endl;

    // for (int i = 0; i < N; i++) cout << "potato " << potato[i] << endl;
    // for (int i = 0; i < N+2; i++) cout << "prefix " << prepotato[i] << endl;

    return 0;
}
// You need to just AC more (this is now free motivation)

/*
5 5 6
2 5
1 3
4 5
3 3
1 2

3
2
2
3
3


3 4 7
2 3
1 2
1 3
2 2

P..P
....
.P.P

*/