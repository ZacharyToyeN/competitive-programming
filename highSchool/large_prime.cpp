// Ues to get large primes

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

// ===============================
int minimum_val = 1e16;

// ===============================

int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);

    int current = minimum_val;

    while (current < minimum_val + 100000) {
        bool is_prime = true;
        if (current == 0 || current == 1) {
            is_prime = false;
        }
        // loop to check if n is prime
        for (int i = 2; i <= (int)sqrt(current) + 1; i++) {
            if (current % i == 0) {
            is_prime = false;
            break;
            }
        }
        if (is_prime) {
            cout << current << " is a prime number " << endl;
            break;
        }
        current++;
    }
    cout << "Finished" << endl;

    return 0;
}
// You need to just AC more (this is now free motivation)