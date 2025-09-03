// https://dmoj.ca/problem/ccc19s2

// numbers too big for sieve, checking if a number is prime in O(sqrt(n)) will have to do then.
#include <bits/stdc++.h>
using namespace std;

const int MN = 1e9 + 3;

// Checks if a number is prime
bool isPrime(int n) {
    for(int i = 2; i <= sqrt(n); i++) {
        if(n % i == 0) return false;
    }
    return true;
}


int32_t main() {
    int T, n;
    cin >> T;
    for(int t = 0; t < T; t++) {
        cin >> n;
        int partial = n * 2; // (i + partial - i)/2 = (partial)/2 = n so the average of i + partial and i are always n
        for(int i = 2; i <= n; i++) {
            if(isPrime(i) && isPrime(partial - i)) {
                cout << i << " " << partial - i << endl;
                break;
            }
        }
    }

    return 0;
}
// You need to just AC more
