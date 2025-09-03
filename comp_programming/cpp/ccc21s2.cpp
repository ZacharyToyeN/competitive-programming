// https://dmoj.ca/problem/ccc21s2
// 10:47
// I know how to get upto subtask 3, not sure about sub 4
// maybe this gets full correct because time complexity is O(MN) = 5e6 ??
#include <bits/stdc++.h>
using namespace std;
const int MN = 5e6;

int r[MN], c[MN];


int main() {
    int N, M, K;
    cin >> N >> M >> K;

    for(int i = 0; i < K; i++) {
        char b;
        int a;
        cin >> b >> a;
        a--;
        if(b == 'R') r[a]++;
        else c[a]++;
    }
    int ans = 0;
    for(int i = 0; i <N; i++) {
        for(int j = 0; j < M; j++) {
            if((r[i] + c[j]) % 2 == 1) ans++;
        }
    }
    cout << ans << endl;


    return 0;
}