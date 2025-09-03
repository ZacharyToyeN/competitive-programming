// https://dmoj.ca/problem/mccc2s2
// It's has dp in the title so it's dp

#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    string qu, ans;
    cin >> N >> qu;
    ans = qu[0];
    for(int i = 1; i < N; i++) {
        if(qu[i] <= ans[0]) ans = qu[i] + ans;
        else ans += qu[i];
    }
    cout << ans << endl;
    return 0;
}