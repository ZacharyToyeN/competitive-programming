// https://dmoj.ca/problem/dmpg16s1

// Start back from scratch
// Less typing?

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 1e5+7;

int p1[MN], p2[MN];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, p1m = 0, p2m = 0;
    cin >> N;
    for(int i = 0; i < N; i++) cin >> p1[i];
    for(int i = 0; i < N; i++) cin >> p2[i];
    sort(p1, p1+N, std::greater<>());
    sort(p2, p2+N, std::greater<>());

    int pnt = 0;
    for(int i = 0; i < N; i++) {
        while(p1[i] <= p2[pnt] && pnt <= N-1) pnt++;
        if(pnt >= N) break;
        if(p1[i] > p2[pnt]) p1m++;
        pnt++;
    }

    pnt = 0;
    for(int i = 0; i < N; i++) {
        while(p2[i] <= p1[pnt] && pnt <= N-1) pnt++;
        if(pnt >= N) break;
        if(p2[i] > p1[pnt]) p2m++;
        pnt++;
    }

    cout << p1m << endl << p2m << endl;
    return 0;
}
// You need to just AC more

/*
7
10 10 10 10 10 10 10
12 9 8 7 6 5 3

*/