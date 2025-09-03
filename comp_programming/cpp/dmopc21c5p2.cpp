// https://dmoj.ca/problem/dmopc21c5p2
// ad-hoc time because I'm a failure

// Observations
// If the sum of the numbers from 1 to N is prime then it's 100% impossible
// Starting with a prime doesn't work
// If N = 1, then it's impossible
// N or NlogN time is required
// If N = 2 or 3 it's impossible
// N = 4 is possible, 4 2 3 1
// N = 5 is possible, 4 5 3 2 1
// N = 6 is possible, 4 5 3 2 1 6
//                    4 9 12 14 15 21

// N = 7: 4  5  3  2  1  6  7
//        4  9 12 14 15 21 28

// If 4 5 3 2 1 . . . . N??? maybe

// O(sum(N)) == O(O^2) because sum(N) = (N*(N-1))/2
// so if (N*(N-1))/2 is prime then it can't work


// Ideas
// Primes become more and more rare with larger numbers so a random order after a certain point should have a low enough chance to be prime

// forgot 1 is not prime, suprised that worked
// since 1 is not prime 1 3 2 works

#include <bits/stdc++.h>
#define ll long long
#define int long long
#define endl "\n"
#define push_back(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 1e6 + 5;


// ehhh simple things are probably better, so lets try just 4 5 3 2 1 6 7 8 9. . . N??? maybe
int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N;
    cin >> N;
    if(N == 1) {
        cout << 1 << endl;
        return 0;
    }
    else if(N == 2) { // all numbers are prime
        cout << -1 << endl;
        return 0;
    }
    else if (N == 3) {
        cout << "1 3 2" <<endl;
        return 0;
    }
    cout << "4 2 3 1";
    for(int i = 5; i <= N; i++) {
        cout << " " << i;

    }
    cout << endl;

    return 0;
}
// You need to just AC more