// https://cses.fi/problemset/task/1732

// Rolling poly hash part 2 but I want to try a different approach
// Create a prefix and a suffix array (Using polynomial hashing, idk any otherway)

// hash collision ( ′～‵ )
#include <bits/stdc++.h>
// #include <fstream>
// #define ll long long
#define int long long
#define endl "\n"
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 1e6 + 3;
const int X = 378454;
const int MOD = 1e9 + 3;
int precomp[MN], prefix[MN], suffix[MN];

int32_t main () {
    cin.sync_with_stdio(0); cin.tie(0);

    string haystack;
    int z, total = 0;
    cin >> haystack;
    z = haystack.length();
    precomp[0] = 1;
    for (int i = 1; i < MN; i++) precomp[i] = precomp[i - 1] * X % MOD; // precomp
    prefix[0] = haystack[0]; // * x ** 0 so it's just * 1
    for (int i = 1; i < z; i++) {
        prefix[i] = (((haystack[i] * precomp[i]) % MOD) + prefix[i - 1]) % MOD;
        if (prefix[i] < 0) prefix[i] += MOD;
    }
    suffix[z - 1] = haystack[z - 1];
    for (int i = z - 2; i >= 0; i--) {
        suffix[i] = (((suffix[i + 1] * X) % MOD) + haystack[i]) % MOD; // moving backwards, but correctly
        if(suffix[i] < 0) suffix[i] += MOD;
    }
    // for (int i = 0; i < z; i++) cout << "Suffix [" << i << "] " << suffix[i] << endl;
    // for (int i = 0; i < z; i++) cout << "Prefix [" << i << "] "  << prefix[i] << endl;
    for (int i = 0; i < z-1; i ++) {
        if (prefix[i] == suffix[z - i - 1]) cout << i + 1 << endl;
    }


    return 0;
}

