// https://dmoj.ca/problem/egoi23p1

// probably still has a problem
#include <iostream>
#include <unordered_map>
using namespace std;
typedef long long ll;
const ll MN = 3e5 + 4;

unordered_map<ll, ll> prices;

int32_t main () {
    cin.sync_with_stdio(0);
    cin.tie(0);
    ll N, Q, price = 0;
    ll diff = 0; // price diff

    cin >> N;
    for (ll i = 0; i < N; i++) {
        ll a;
        cin >> a;
        prices[a]++;
        price += a;
    }
    cin >> Q;
    for(ll i = 0; i < Q; i++) {
        string qtype;
        ll x, y;
        cin >> qtype >> x;
        if(qtype == "INFLATION") {
            diff += x;
            price += x * N;
        }
        else {
            cin >> y;
            if(x == y) {
                cout << price << endl;
                continue;
            }
            price += (y - x) * prices[x - diff];
            prices[y - diff] += prices[x - diff];
            prices[x - diff] = 0;
        }
        cout << price << endl;
    }


    return 0;
}
/*
3
1 4 1
5
SET 1 1
SET 3 4
INFLATION 2
SET 3 1
SET 6 4
*/