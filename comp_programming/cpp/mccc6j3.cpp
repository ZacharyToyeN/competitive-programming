// https://dmoj.ca/contest/mccc6j3
// I'm failing so hard if I can't solve j3
#include <bits/stdc++.h>
#define int long long
using namespace std;
const int MN = 1e6 + 3;
int N;
string str;

int idxG[MN], prefB[MN], prefR[MN], cnt = 1;

int32_t main() {
    idxG[0] = 0;

    cin >> N >> str;
    for(int i = 1; i <= N; i++) { // 1 indexed
        if(str[i-1] == 'G') {
            idxG[cnt] = i-1;
            cnt++;
        }
        if(str[i-1] == 'R') prefR[i]++;
        if(str[i-1] == 'B') prefB[i]++;
        prefB[i] += prefB[i - 1];
        prefR[i] += prefR[i - 1];
    }
    idxG[cnt] = N;
    cnt++;

    int ans = 0;
    for(int i = 1; i < cnt-1; i++) {
        // cout << "i " << i << endl;
        // The number of Rs before the G, * the number of Bs after the G
        // cout << idxG[i] << " " << idxG[i-1] << " " << idxG[i+1] << " " << i << endl;
        ans += (prefR[idxG[i]] - prefR[idxG[i-1]])*(prefB[idxG[i + 1]] - prefB[idxG[i]]);
    }
    cout << ans << endl;

    return 0;
}
// You need to just AC more

/**
8
RRRGBBGB

9
RGBRGBRGB

16
RGRGRGRGRGRGBBB

13
GGGGRGBGGBBRB

*/