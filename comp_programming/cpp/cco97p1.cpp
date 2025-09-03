// https://dmoj.ca/problem/cco97p1
// You need to just AC more (this is now free motivation)

// looks like ccc23s1 but 5 * more characters and 100 queries. So 500 times more as a constant factor?
// String hashing? Trie ?
// Ok template Manacher's algorithm, lets see if I understand this

// Shouldn't this be linear?

#include <bits/stdc++.h>
#include <fstream>

using namespace std;

const int MN = 250000;
int lps[MN + 5]; // Longest palindrome substring (with the middle at N) ex. 12321 is 3 because its 2 past the mid + 1;
int lpse[MN + 5]; // Longest palindrome substring even (with the middle at i + 0.5) so the middle is between i and i + 1.
// Using i as the middle

int main() {
    int N;
    // ifstream cin;
    // cin.open ("cco97p1Test.txt");
    cin >> N;
    for(int n = 0; n < N; n++) {
        string s;
        cin >> s;
        int l = 0, r = 0, le = 0, re = 0; // le and re are left even and right even
        // Left and right are the the bounardies of the right most palindrome found so far.
        // This can be used for finding partial lengths of palindromes that are within [l, r].
        // Because Let l = 0 and r = 15. 1213121A121312111BA To find the length of the for the 9th element, it's going to be
        // greater than or equal to the lps[5] (9 and 5 are equal distance away from the middle). because the palindrome [l, r] is the same on
        // both sides. It could be greater than lps[5] because the palindrome at 9 could include characters outside of the [l, r] palindrome.
        for(int i = 0; i < MN; i++) {
            lps[i] = 0;
            lpse[i] = 0;
        }

        for(int i = 0; i < (int)s.size(); i++) {
            // cout << "l " << l << " r "  << r << endl;
            int mid = (l + r) / 2;
            // First check if i is within [l, r]
            int j = 0;
            if (l < i && i < r) {
                // Limiting the size of the palidrome to r - i for now before using the previous algorithm
                lps[i] = min(r - i, lps[mid + (mid - i)]); // Yea mid * 2 - i is better
                j = lps[i];
            }
            // run previous attempts algorithm
            while (i - j >= 0 && i + j < (int)s.size()) {
                if(s[i - j] == s[i + j]) lps[i]++;
                else {
                    // cout<< i << " final " << lps[i] << endl;
                    break;
                }
                j++;
            }
            // If the a new right most palindrome was found
            if(lps[i] + i > r) {
                r = lps[i] + i;
                l = i - lps[i] + 1;
            }


            // Do even parity now?
            // First check if [i, i+1] is within [l, r]
            j = 0;
            mid = (le + re + 1)/2;
            if (le < i && i + 1 < re) {
                // Limiting the size of the palidrome to r - i for now before using the previous algorithm
                lpse[i] = min(re - (i + 1), lpse[mid + (mid - i)]); // Yea mid * 2 - i is better
                j = lpse[i];
            }
            // between i and i+1
            //  l        r
            // CABBABBABBAASDTYFUJKTYJGFDS
            // 01234567891234567890
            // 002005002010000000000000000
            // (10 - 1 + 1)/2 = 5

            // run previous attempts algorithm
            while (i - j >= 0 && i + j + 1 < (int)s.size()) {
                if(s[i - j] == s[i + j + 1]) lpse[i]++;
                else break;
                j++;
            }
            // If the a new right most palindrome was found
            if(lpse[i] + i > re) {
                re = lpse[i] + i;
                le = i - lpse[i];
            }
        }

        // Find the best one
        int best = 0;
        string ans = "";
        for(int i = 0; i < (int)s.size() - 1; i++) {
            if(lps[i] * 2 - 1 > best) {
                // cout << i - lps[i] << " " << lps[i] << endl;
                ans = s.substr(i - lps[i] + 1, lps[i]*2-1);
                best = lps[i] * 2 - 1;
            }
            if(lpse[i] * 2 > best) {
                // cout << "TEST " << i - lpse[i]  << " " << lpse[i] * 2 << endl;
                ans = s.substr(i - lpse[i] + 1,lpse[i]*2);
                best = lpse[i] * 2;
            }
        }
        // for(int j = 0; j < s.size(); j++) cout << j << " " << lps[j] << endl;
        cout << ans << endl << best << endl;
    }

    return 0;
}

/*
2
ABABABABABABBAABBAABABABABABBABABABABABABABAABAB
ABBABBA


AABABABABABBABABABABABABABAA
BABABABA
ABABABABABABAB
ABABABAABABABAB
12345678901234567890


N = 10
i = 2
0123456789
L     R
  i j
ABCBCBADDD
  3 3

1
AHAHJHFYUBNMLOIUYTREERTYUIOLMNBAGWOIS


*/