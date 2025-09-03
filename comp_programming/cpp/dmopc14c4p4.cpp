// https://dmoj.ca/problem/dmopc14c4p4


// didn't sovle a problem yestertoday.. ... .. aHHHHHHHHH

// strings, checking every 9 letters using sliding window
// probably to slow because time complexity should be N*M
// where M is the length of each string
// hmmm how to be fast

#include <bits/stdc++.h>
#define ll long long
// #define int long long    
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 5e5 + 5;

string keys[MN];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    string encrypted, answer = "KeyNotFoundError";
    int N, k;
    bool breaker = false;
    cin >> encrypted;
    cin >> N;
    k = encrypted.length();
    for (int i = 0; i < N; i++) cin >> keys[i];
    for (int i = 0; i < N; i++) {
        string window = "";
        // cout << "window is " << window << endl;
        map<char, char> decode = {};
        for (int j = 0; j < 26; j++) {
            auto temp = static_cast<char>('A'+j);
            decode.insert({keys[i][j], temp}); // set up a dict, with the decoding
            // cout << "DECODE " << temp << keys[i][j] << endl;
        }

        for (int j = 0; j < 9; j++) {
            window += decode[encrypted[j]];
        }

        if (window == "HAILHYDRA") {
            breaker = true;
            answer = "";
            for (int j = 0; j < k; j++) answer += decode[encrypted[j]];
            break;
        }
        for (int j = 9; j < k; j++) {
            // cout << "window is  " << window << endl;
            window = window.substr(1, window.size() - 1); // remove first character like window = window[1:]
            window += decode[encrypted[j]];
            if (window == "HAILHYDRA") {
                breaker = true;
                answer = "";
                for (int j = 0; j < k; j++) answer += decode[encrypted[j]];
                break;
            }
        }
        if (breaker) break;
        // cout << "window is  " << window << endl;
    }
    cout << answer << endl;
    return 0;
}
// You need to just AC more (this is now free motivation)

/*
HALOVJEGBRMCZFSUYQKIDNTXWP
ABCDEFGHIJKLMNOPQRSTUVWXYZ

HELLOWORLDANDHAILHYDRA
GVCCSTSQCOHFOGHBCGWOQH

GVCCSTSQCOHFOGHBCGWOQH
5
ZTKJFCMLBGVPORSIEUQYHDANXW
QURVLGJKWAYHBONPSXFETMIDZC
IANUJTHMVXBLCDGQZKFYOWPSER
UWBPCEKGFZLMJDYSOAQHRIXVNT
HALOVJEGBRMCZFSUYQKIDNTXWP
*/