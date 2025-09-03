// https://cses.fi/problemset/task/1753
// rolling polynomial hash
// Changes: No more use of "float" type, precomputed powers, removed modulo function
// am I getting overloaded?
#include <bits/stdc++.h>
// #define ll long long
#define int long long
#define endl "\n"
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 0;
const int X = 28;
const int MOD = 1e6 + 3;
int precomp[MOD];

// returns a % b
int modulo(int a, int b) {
    while (a > b) a -= b;
    return a;
}

int32_t main () {
    cin.sync_with_stdio(0); cin.tie(0);
    string haystack, pattern;

    precomp[0] = 1;
    for (int i = 1; i < MOD; i++) precomp[i] = (precomp[i - 1] * X) % MOD;

    cin >> haystack;
    cin >> pattern;
    int z = pattern.length();
    int patHash = 0, curHash = 0, total = 0;

    for(int i = 0; i < z; i++) patHash = ((patHash + (pattern[i] * (precomp[z - i - 1] % MOD) % MOD)) % MOD);
    if (patHash < 0) patHash += MOD;
    for(int i = 0; i < z; i++) curHash = ((curHash + (haystack[i] * (precomp[z - i - 1] % MOD) % MOD)) % MOD);
    if (curHash < 0) curHash += MOD;
    if(curHash == patHash) total ++;
    for(int i = z; i < haystack.length() + 1; i++) {
        curHash = ((((curHash - (haystack[i - z] * (precomp[z - 1] % MOD) % MOD)) * X) + haystack[i]) % MOD);
        if (curHash < 0) curHash += MOD; // important because mod decides to go negative
        if (curHash == patHash) total++;
    }
    cout << total << endl;
    return 0;
}

