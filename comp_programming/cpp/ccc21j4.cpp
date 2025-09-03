// https://dmoj.ca/problem/ccc21j4
// I can't read properly. . .

// If there are x L books, y M books and z S books
// then the [0, x) must be L books and then [x, y) must be medium and [y, num books) must be small


#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 5e5 + 5;

vector<int> small, med, large;
int placeL[4], placeM[4], placeS[4]; // [L, M, S] sections


int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N;
    string s;
    cin >> s;
    N = s.size();
    for(int i = 0; i < N; i++) {
        if(s[i] == 'S') small.pb(i);
        else if(s[i] == 'M') med.pb(i);
        else large.pb(i);
    }
    int numL = large.size();
    int numM = med.size();
    int numS = small.size();
    int cutL = numL; // max exclusive
    int cutM = numL + numM;
    int cutS = numM;

    // can just divide everything into what section its int

    for(int i = 0; i < large.size(); i++) {
        if(large[i] >= cutL && large[i] < cutM) placeL[1]++;
        else if(large[i] >= cutM)placeL[2]++;
    }
    for(int i = 0; i < med.size(); i++) {
        if(med[i] < cutL) placeM[0]++;
        else if(med[i] >= cutM) placeM[2]++;
    }
    for(int i = 0; i < small.size(); i++) {
        if(small[i] < cutL) placeS[0]++;
        else if(small[i] < cutM) placeS[1]++;
    }
    // cout << "Large" << endl; for(int i = 0; i < 3; i++) cout << placeL[i] << endl;cout << "Med" << endl;
    // for(int i = 0; i < 3; i++) cout << placeM[i] << endl;cout << "Small" << endl;
    // for(int i = 0; i < 3; i++) cout << placeS[i] << endl;

    int ans = 0;
    // Always try to make only 1 swap
    // Large to mid
    ans += min(placeL[1], placeM[0]);
    if(placeL[1] > placeM[0]) {
        placeL[1] -= placeM[0];
        placeM[0] = 0;
    }
    else {
        placeM[0] -= placeL[1];
        placeL[1] = 0;
    }

    // Large to small
    ans += min(placeL[2], placeS[0]);
    if(placeL[2] > placeS[0]) {
        placeL[2] -= placeS[0];
        placeS[0] = 0;
    }
    else {
        placeS[0] -= placeL[2];
        placeL[2] = 0;
    }
    // Medium to small
    ans += min(placeM[2], placeS[1]);
    if(placeM[2] > placeS[1]) {
        placeM[2] -= placeS[1];
        placeS[1] = 0;
    }
    else {
        placeS[1] -= placeL[2];
        placeM[2] = 0;
    }
    // Then deal with the ones that don't match
    int leftover = placeL[1] + placeL[2] + placeM[0] + placeM[2] + placeS[0] + placeS[1];
    ans += leftover/3 * 2; // I think

    cout << ans << endl;

    return 0;
}
// You need to just AC more
/*


LLLSLSSL
LLLLLSSS
01234567 
numL = 5
numS = 3

Incorrect positions S: S, 3
Incorrect positions L: L, 7
Total swaps: 5



*/