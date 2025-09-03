// https://dmoj.ca/problem/dmopc15c1p3
// --Previously failed--
// Yea, GATE is a great anime, (and perhaps propaganda)
// If there are multiple possible shifts, output the smallest. ah

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 5e3 + 4;
const string alpha = "abcdefghijklmnopqrstuvwxyz";
int c[MN];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    string t, p, ans = "";
    int lowest = 0;
    cin >> t >> p;
    for(int i = 0; i < t.length(); i++) c[i] = t[i] - 'a';


    string w = ""; // the window
    bool good = false;
    for(int i = 0; i < 26; i++) {
        ans = "";
        for(int j = 0; j < t.length(); j++) {
            ans += alpha[(c[j] + i) % 26];
            if(j >= p.length()) {
                if(ans.substr(j-p.length(),p.length()) == p) {
                    good = true;
                }
            }
        }
        if(good) {
            lowest = i;
            break;
        }
    }

    cout << 26 - lowest<< endl << ans << endl;
    return 0;
}