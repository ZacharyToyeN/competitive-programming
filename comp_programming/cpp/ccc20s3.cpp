// https://dmoj.ca/problem/ccc20s3
// polynomial hashing part II
// put mod everywhere

// Use a freqencey array + sliding window to determine if from [a:b] is a permutation of the needle
// if so put it in set, then just output the size of the set

// increasing MOD and X
// MOD is now prime (I hope)

// modding everything now
// before there was a problem where I didn't mod everything so the number could be above the mod which is a issue


#include <bits/stdc++.h>
#define ll long long
#define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 2e5 + 3;
const int MOD = 10000000000000061; // not even sure if this is prime but my program says it is, but I don't trust myself. . .
const int X = 492;
int powers[MN]; // pow() is bad because it makes doubles
set<int> substrings; // only keeps unique elements
int freq[27], reqfreq[27];

int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    powers[0] = 1;
    for (int i = 1; i < MN; i++) powers[i] = (powers[i-1] * X) % MOD;
    int curhash = 0;
    string haystack, needle;
    cin >> needle >> haystack;
    int k = needle.length();

    for (int i = 0; i < k; i++) {
        reqfreq[needle[i] - 'a']++;
        freq[haystack[i] - 'a']++;
        curhash = (curhash + (haystack[i] * powers[k - i - 1] % MOD)) % MOD;
        if (curhash < 0) curhash += MOD;
    }
    if (memcmp(freq, reqfreq, sizeof(freq)) == 0) {
        substrings.insert(curhash);
    }
    for (int i = k; i < (int)haystack.length(); i++) {
        freq[haystack[i - k] - 'a']--;
        freq[haystack[i] - 'a']++;
        curhash = (((curhash - (haystack[i - k] * (powers[k - 1] % MOD)) % MOD) * X) + haystack[i]) % MOD; // keep the hash going, because theres almost no cost
        if(curhash < 0) curhash += MOD; // not happening but just in case
        if (memcmp(freq, reqfreq, sizeof(freq)) == 0) substrings.insert(curhash); // compare freq arrays
    }
    cout << substrings.size() << endl;
    return 0;
}
// You need to just AC more (this is now free motivation)