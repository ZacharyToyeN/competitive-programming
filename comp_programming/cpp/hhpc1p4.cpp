// https://dmoj.ca/problem/hhpc1p4
// How am I supposed to know Simon's Favourite Factoring Trick? would have never have got this

// Prime sieve + prime factorization!!! maybe faster?
#include <bits/stdc++.h>
#define int long long
using namespace std;

const int MN = 1e7 + 5;

bool sieve[MN]; // sieve can go up to sqrt(c) because only need to check numbers up to that
int primes[MN];
int primeCnt[MN];

int32_t main() {
    int c, T;
    cin >> T;
    memset(sieve, true, sizeof(sieve));
    for(int i = 2; i * i < MN; i++) {
        // cout << "h " << i  << endl;
        if(!sieve[i]) continue;
        // cout << "prime " << i << endl;
        for(int j = i * i; j <= MN; j+=i) sieve[j] = false;
    }

    int cnt = 0;
    for(int i = 2; i < MN; i++) {
        if(sieve[i]) {
            primes[cnt] = i;
            cnt++;
        }
    }
    // for(int i = 0; i < 10; i++) cout << primes[i] << endl;

    for(int t = 0; t < T; t++) {
        cin >> c;
        int start = c;
        c*=c;
        memset(primeCnt, 0, sizeof(primeCnt));
        cnt = 0;
        while(c != 1) {
            // cout << c << endl;
            if(c % primes[cnt] == 0) {
                // cout << primes[cnt] << " is a prime of  " << c  << " count: " << cnt << endl;
                primeCnt[cnt]++;
                c /= primes[cnt];
                cnt = 0;
            }
            else cnt++;
        }
        // cout << "Here " << endl;
        int ans = 1;
        for(int i = 0; i < start; i++) {
            ans *= (primeCnt[i] + 1);
        }
        cout << ans << endl;

        // int tot = 0;
        // for(int i = 1; i <= c; i++) {
        //     // cout << c << "^2 % " << i << " = " << (c*c % i) << endl;
        //     if(c*c % i == 0 && i == c) tot++;
        //     else if(c*c % i == 0) {
        //         tot+=2;
        //     }
        // }
        // cout << tot << endl;
    }

    return 0;
}