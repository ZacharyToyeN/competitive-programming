// https://dmoj.ca/problem/hhpc1p1
// this isn't so bad, should be O(N) or O(NlogN)
// sliding window but slightly different?
#include <bits/stdc++.h>

using namespace std;

int main() {
    int N, T;
    string s;
    cin >> T;
    for(int t = 0; t < T; t++) {
        cin >> N;
        cin >> s;
        int l = 0, r = 0, best = 0; // left inclusive, right inclsuive.
        char cur = s[0]; // character that the substring is made of
        int skipped = -1; // where the skip happened
        while(r != N) {
            // cout << r << " " << s[r] << " "  << skipped << endl;
            if(s[r] == cur) { // basic
                r++;
            }
            else {
                if(skipped == -1) { // not used the skip
                    skipped = r;
                    r++;
                }
                else { // already skipped
                    l = skipped;

                    // "hacky" stuff ?
                    // if(r <  N) {
                    //     if(s[r+1] == cur)
                    // }
                    if (l - r <= 2) {
                        r = skipped; // double check this
                        cur = s[r];
                    }
                    skipped = -1;
                    // cout << "l "  << l << " r " << r << endl;
                    // break;
                }
            }
            if(r - l > best) best = r - l;
        }
        // wanna do this but what about reversing the string and doing it again (will change it tle)
        // if(skipped != -1 && best != N) best++;
        reverse(s.begin(), s.end());
        l = 0, r = 0; // left inclusive, right inclsuive.
        cur = s[0]; // character that the substring is made of
        skipped = -1; // where the skip happened
        while(r != N) {
            if(s[r] == cur) r++;
            else {
                if(skipped == -1) { // not used the skip
                    skipped = r;
                    r++;
                }
                else { // already skipped
                    l = skipped;
                    if (l - r <= 2) {
                        r = skipped; // double check this
                        cur = s[r];
                    }
                    skipped = -1;
                }
            }
            if(r - l > best) best = r - l;
        }

        cout << best << endl;
    }


    return 0;
}
/*
1
9
aaabaaaba


1
10
aaababbbbb


1
5
baaaa

*/