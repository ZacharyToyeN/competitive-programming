// https://dmoj.ca/contest/mccc6s1
// Practice for ics4u exam
// golf dp, very cool

#include <bits/stdc++.h>

using namespace std;
const int MN = 1e6 + 5;
int dp[MN];
int z[MN];


int main() {
    int N, K;
    string s;
    cin >> N >> K >> s;
    int tot = 0; // un collapsed
    bool streak = false;
    int zeroLine = 0, zeroCnt = 0;

    for(int i = 0; i < N; i++) {
        if(s[i] == '1' && !streak) {
            z[zeroCnt] = zeroLine;
            zeroLine = 0;
            streak = true;
            tot++;
        }
        else {
            if(streak) {
                streak = false;
                zeroLine = 1;
            }
        }
    }
    // Run dp
    for(int i = 0; i < K; i++) {
        for(int j = 0; j < zeroCnt; j++) {
            if(i - z[j] > 0)
        }
    }


    return 0;
}
// You need to just AC more