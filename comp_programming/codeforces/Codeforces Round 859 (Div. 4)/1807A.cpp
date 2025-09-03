// https://codeforces.com/contest/1807/problem/0?e4f5ae4b42fbfda61290dfc0030ba520ac0d241bd87d06661d3e949667618ce2=1

#include <bits/stdc++.h>
#define ll long long
using namespace std;

const int INF = 0x3f3f3f3f;
// const int MN = 0;

int main () {
    cin.sync_with_stdio(0); cin.tie(0);
    int N;
    cin >> N;
    for (int i = 0; i < N; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        if (a + b == c) cout << "+\n";
        else cout << "-\n";
    }
    return 0;
}