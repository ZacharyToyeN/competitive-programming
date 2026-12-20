// https://codeforces.com/contest/2167/problem/D
// prime factorization?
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
const int MN = 2e5+5;
const int MOD = 1e9 + 7;

long long arr[MN], primes[100];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    // Generate primes that multiple up to 1e18
    long long a = 1;
    int p = 2, idx=0;
    while (a < 1e18) { 
        bool prime = true;
        for(int i = 2; i < floor(sqrt(p))+1; i++) if(p % i == 0) prime = false; // navie implementation

        if(prime) {
            primes[idx] = p;
            a *= p;
            idx++;
        }
        p++;
    }

    int T;
    cin >> T;
    for(int t = 0; t < T; t++) {
        int n;
        bool good = false;
        cin >> n;
        for(int i = 0; i < n; i++) cin >> arr[i];
        for(int i = 0; i < idx; i++) {
            for(int j = 0; j < n; j++) {
                if(arr[j] % primes[i] != 0) good = true;
            }
            if(good) {
                cout << primes[i] << endl;
                break;
            }
        }
    }

    return 0;
}
// You need to just AC more