// https://dmoj.ca/problem/aaaa1p2

// for every interval between lights...
// you need to check how far each light should go?
// given x ppl between then add points l1 and l2. Let's call these a1, a2, a3 .. an (note that a1 = l1 and an = l2)
// then for that interval the cost is (l2 - l1) - the largest interval between points ai and aj for i,j in a and i+1==j.

// forgot all lights > ppl somehow
#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MOVES[4][2] = {{0,1},{0,-1},{1,0},{-1,0}};
const int MN = 2e5 + 5;
const int MOD = 1e9 + 7;
int lights[MN], ppl[MN]; 

// assuming lights and ppl are in ascending order ... ok maybe it's not sorted?
int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, M, place = 0;
    long long tot = 0;
    cin >> N >> M;
    for(int i = 0; i < N; i++) cin >> lights[i];
    for(int i = 0; i < M; i++) cin >> ppl[i];
    sort(lights, lights+N);
    sort(ppl, ppl+M);
    // find for left side
    if(ppl[0] < lights[0]) {
        tot += lights[0] - ppl[0];
        while(place < M-1 && lights[0] > ppl[place]) place++;
    }
    while(place < M-1 && lights[0] > ppl[place]) place++;
    for(int i = 0; i < N-1; i++) {
        if(ppl[place] > lights[i+1]) continue; // no ppl between the lights
        if(place == M-1 && ppl[place] < lights[i]) continue;
        // cout << "check " << i << " place " << place << endl;
        int largest = ppl[place] - lights[i]; // gap
        while(place < M-1 && ppl[place+1] < lights[i+1]) { // while the next person is within range
            largest = max(largest, ppl[place+1] - ppl[place]);
            place++;
        }
        // right side
        largest = max(largest, lights[i+1]-ppl[place]);
        // cout << "ading " << lights[i+1]-lights[i]-largest << endl;
        tot += lights[i+1]-lights[i]-largest;
        if(place < M-1) place++;
    }

    // find for right side
    if(ppl[M-1] > lights[N-1]) {
        tot += ppl[M-1] - lights[N-1];
    }
    cout << tot << endl;

    return 0;
}
// You need to just AC more

/*

5 5
1 2 20 30 40
5 6 7 8 9
*/