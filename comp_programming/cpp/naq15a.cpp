// https://dmoj.ca/problem/naq15a
// Math + loop ?

// 2 spares ;-;

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 1000;

int basePow[MN];
int base10 (string num, int base) {
    int tot = 0;
    reverse(num.begin(), num.end());
    for(int i = 1; i <= num.length();i++) basePow[i] = basePow[i-1] * base;
    for(int i = 0; i < num.length();i++) {
        char foundNum = num[i];
        int finalNum = -1;
        if (foundNum >= 'a' && foundNum <= 'z') finalNum = foundNum-'a'+10;
        else finalNum = foundNum - '0';
        if(finalNum >= base && !(finalNum == 1 && base == 1)) {
            return INF;
        }
        tot += finalNum * basePow[i];
    }
    return tot;
}


int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    basePow[0] = 1;
    int N;
    cin >> N;
    for (int z = 0; z < N; z++ ){
        string a, b, c;
        char op, eq;
        string ans = "";
        cin >> a >> op >> b >> eq >> c;
        for (int i = 1; i <= 36; i++) {
            bool good = false;
            if(op == '+') {
                if(base10(a, i) == INF || base10(b, i) == INF || base10(c, i) == INF) continue;
                if (base10(a, i) + base10(b, i) == base10(c, i)) good = true;
            }
            if(op == '*') {
                if(base10(a, i) == INF || base10(b, i) == INF || base10(c, i) == INF) continue;
                if (base10(a, i) * base10(b, i) == base10(c, i)) good = true;
            }
            if(op == '-'){
                if(base10(a, i) == INF || base10(b, i) == INF || base10(c, i) == INF) continue;
                if (base10(a, i) - base10(b, i) == base10(c, i)) good = true;
            }
            if(op == '/') {
                if(base10(a, i) == INF || base10(b, i) == INF || base10(c, i) == INF) continue;
                if ((double)base10(a, i) / (double)base10(b, i) == base10(c, i)) good = true;
            }
            if(i ==36 && good == true) ans += '0';
            else if(good == true && i >= 10) ans += 'a' + i - 10;
            else if(good == true) ans += to_string(i);
        }


        if (ans == "") cout << "invalid" << endl;
        else cout << ans << endl;
    }

    return 0;
}
// You need to just AC more (this is now free motivation)


/*
8
6ef + d1 = 7c0
3 / 2 = 1
444 / 2 = 222
10111 * 11 = 1000101
10111 * 11 = 111221
5k - 1z = 46
1111111111 - 1111111 = 111
2048 - 512 = 1536


1
1111111111 - 1111111 = 111


*/