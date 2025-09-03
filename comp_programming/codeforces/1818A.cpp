// https://codeforces.com/contest/1818/problem/0

// compare all against first line

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 100 + 5;
char me[MN];

int main () {
    cin.sync_with_stdio(0); cin.tie(0);
    int t, n, k;
    char temp;
    cin >> t;
    for (int z = 0; z < t; z++ ) {
        int total = 1;
        cin >> n >> k;
        for (int i = 0; i < k; i ++) {
            cin >> me[i];
        }
        cout << endl;
        for (int i = 1; i < n; i ++) {
            bool switchblade = false;
            for(int j = 0; j < k; j++ ) {
                cin >> temp;
                if (temp != me[j]) {
                    switchblade = true;
                }
            }
            if(!switchblade) total++;
        }
        cout << total << endl;


    }
    return 0;
}

