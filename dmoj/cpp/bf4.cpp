// https://dmoj.ca/problem/bf4
// rolling polynomial hash
// Mentally I was indexing from 1, but yea the problem indexs from 0
// WA will only come from hash collisions now I think
// Why is this only 5p?
#include <bits/stdc++.h>
// #define ll long long
#define int long long
#define endl "\n"
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 1e6 + 3;
const int X = 2353624;
const int MOD = 2e9 + 11; // the funny number from the slides
int precomp[MN];


int32_t main () {
    cin.sync_with_stdio(0); cin.tie(0);
    string haystack, pattern;
    bool breaker = false;
    precomp[0] = 1;
    for (int i = 1; i < MN; i++) precomp[i] = (precomp[i - 1] * X) % MOD;

    cin >> haystack;
    cin >> pattern;
    int z = pattern.length();
    int patHash = 0, curHash = 0;

    for(int i = 0; i < z; i++) patHash = ((patHash + (pattern[i] * (precomp[z - i - 1] % MOD) % MOD)) % MOD);
    if (patHash < 0) patHash += MOD;
    for(int i = 0; i < z; i++) curHash = ((curHash + (haystack[i] * (precomp[z - i - 1] % MOD) % MOD)) % MOD);
    if (curHash < 0) curHash += MOD;
    if(curHash == patHash) {
        cout << 0 << endl;
        breaker = true;
    }
    else {
        for(int i = z; i < (int)haystack.length() + 1; i++) {
            curHash = ((((curHash - (haystack[i - z] * (precomp[z - 1] % MOD) % MOD)) * X) + haystack[i]) % MOD);
            if (curHash < 0) curHash += MOD; // important because mod decides to go negative
            if (curHash == patHash) {
                cout << i - z + 1 << endl;
                breaker = true;
                break;
            }
        }
    }
    if(!breaker) cout << "-1" << endl;
    return 0;
}