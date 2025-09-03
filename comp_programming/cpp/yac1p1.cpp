// https://dmoj.ca/problem/yac1p1
// sort both men and women, then pair the top with the top and so on.
// only train the top 2, training them to be equal.


// ok it's probably a mod problem
// yes I know I'm using bad var name, K is not constant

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
const int MOD = 1e9+7;

int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, K;
    cin >> N >> K;

    vector<int> men, women;
    for (int i = 0; i < N; i++) {
        int a;
        cin >> a;
        men.pb(a);
        cin >> a;
        women.pb(a);
    }
    sort(men.begin(), men.end(), greater<int>());
    sort(women.begin(), women.end(), greater<int>());

    int total = 0;
    for (int i = 0; i < N; i++) {

        cout << "Looking at " << men[i] << " * " << women[i] << "  adds " << men[i] * women[i]<< endl;
        total = (total + (men[i] * women[i] % MOD) % MOD) % MOD;
        cout << "Total is now " << total << endl;

    }
    while(K) {
        if(men[0] > women[0]) {
            women[0] ++;
            total+=men[0];
        }
        else {
            men[0] ++;
            total+=women[0];
        }
        K--;
        men[0] %= MOD;
        women[0] %= MOD;
        total %= MOD;
    }

    cout << total << endl;

    return 0;
}
// You need to just AC more (this is now free motivation)