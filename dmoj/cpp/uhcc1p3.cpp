// https://dmoj.ca/problem/uhcc1p3
// I should solve every problem . . . (I'm not going to D: )
// forgot moving the pig to the front

// Truly sabotaged myself by messing up suf array
#include <bits/stdc++.h>
#define ll long long
#define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 1e6 + 6;

int pigs[MN], suf[MN];

int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, L;
    cin >> N >> L;
    for(int i = 0; i < N; i++) cin >> pigs[i];
    suf[N-1] = pigs[N-1];
    for(int i = N-2; i >= 0; i--) suf[i] = min(pigs[i], suf[i+1]);

    int h = 0;
    int totW = 0;
    int num = 0;
    int skipped = 0;
    bool breaker = false;

    int best = 0;
    for(int i = 0; i < N; i++) {
        int nextPig = pigs[i];
        totW += nextPig;
        num++;
        h = max(h, nextPig);
        if(totW > L) {
            if(skipped == 1) {
                best = num-1;
                breaker = true;
            }
            else {
                skipped = 1;
                num--;
                totW -= h;
            }
        }
        if(breaker) break;
    }
    if(!breaker) {
        cout << N-skipped << endl;
        return 0;
    }

    int w = 0;
    int finalI = 0;
    for(int i = 0; i < N; i++) {
        if(w+pigs[i] <= L) w+=pigs[i];
        else break;
        finalI++;
    }
    if(w + suf[finalI] <= L) finalI++;
    cout << max(finalI, best) << endl;

    // for(int i = 0; i < N; i++) cout << "suf " << suf[i] << endl;

/*
6 6
1 1 1 1 7 1

8 6
1 1 1 1 7 1 10 10
*/




    // int heaviest = 0, tot = 0, num = 0;
    // bool skipped = false;
    // int skipping = -1;
    // for(int i = 0; i < N; i++) {
    //     cout << "At "<< i << ": " << tot << " heavy: " << heaviest << " skipped: " << skipped << " num: " << num << endl;
    //     num++;
    //     tot += pigs[i];
    //     if(pigs[i] > heaviest) {
    //         heaviest = pigs[i];
    //     }
    //     if(tot > L) {
    //         if(!skipped) {
    //             skipping = num;
    //             num--;
    //             tot -= heaviest;
    //             skipped = true;
    //         }
    //         else {
    //             cout << "E" << num-1 << " "  << skipping << endl;
    //             cout << max(num-1, skipping) << endl;
    //             // cout << "AT " << i << endl;
    //             return 0;
    //         }
    //     }
    // }
    // cout << num << endl;
    return 0;
}
// You need to just AC more
/*
8 11
1 1 9 1 1 1 1 1

*/