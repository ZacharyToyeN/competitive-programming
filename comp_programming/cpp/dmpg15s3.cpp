// https://dmoj.ca/problem/dmpg15s3
// Am I under thinking this or is it easy?
// check a and a+1, if both a higher than d, than subtract d from the total, else subtract min(a, a+1)
// oops forgot a print statment
#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 1e5 + 4;

int flower[MN];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, M, a, d, total = 0;
    cin >> N;
    for (int i = 0; i < N; i++) {
        cin >> flower[i];
        total += flower[i];
    }
    cin >> M;
    for (int i = 0; i < M; i++) {
        cin >> a >> d;
        a--;
        if (flower[a] > d && flower[a+1] > d) total -= d;
        else total -= min(flower[a], flower[a+1]);
    }
    cout << total << endl;
    return 0;
}
// You need to just AC more (this is now free motivation)