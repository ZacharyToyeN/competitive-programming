// https://dmoj.ca/problem/uhcc1p2
// I should solve every problem . . . (I'm not going to D: )

// Can't read, though it was much harder
// sliding window my best friend O(KN)

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 1e4 + 4;

int pref[MN];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int K, N;
    string seq;
    cin >> K >> seq >> N;
    for(int i = 0; i < N; i++) {
        // cout << "pref ";for(int i = 0; i < K; i++) {cout << pref[i] << " ";}cout << endl;
        string pat, window;
        cin >> pat;
        int s = pat.size();
        window = seq.substr(0, s);
        for(int i = 0; i < K-s+1; i++) {
            // cout << window << " and " << pat << " " << s << endl;
            if(window == pat) {
                pref[i]++; // increment the range(i, i+len string)
                pref[i+s]--;
                // cout << (i+s) << "sub" << endl;
            }
            window = window.substr(1, s);
            window += seq[i+s];
        }
    }
    int tot = 0, ans =  0;
    for(int i = 0; i < K; i++) {
        // cout << "tot " << tot << endl;
        tot += pref[i];
        if(tot >= 2) ans++;
    }
    // cout << "pref ";for(int i = 0; i < K; i++) {cout << pref[i] << " ";}cout << endl;
    cout << ans << endl;

    return 0;
}
// You need to just AC more