// https://dmoj.ca/problem/ccc23s1
// 9:59pm
// oops, over sight
#include <bits/stdc++.h>
using namespace std;
const int MN = 2e5 + 5;

int top[MN], bot[MN];

int main() {
    cin.sync_with_stdio(0);
    cin.tie(0);
    int C;
    cin >> C;
    for(int i = 0; i < C; i++) cin >> top[i];
    for(int i = 0; i < C; i++) cin >> bot[i];

    int tot = 0;
    if(top[0]) tot += 3;
    for(int i = 1; i < C; i++) {
        if(!top[i]) continue;
        tot += 3;
        if(top[i-1]) tot-=2;
    }
    if(bot[0]) {
        tot += 3;
        if(top[0]) tot-=2;
    }
    for(int i = 1; i < C; i++) {
        if(!bot[i]) continue;
        tot += 3;
        if(bot[i-1]) tot-=2;
        if(i % 2 == 0 && top[i]) tot-=2;
    }
    cout << tot << endl;


    return 0;
}
/*
7
0 0 1 1 1 0 0
0 0 1 1 1 0 0

7
0 0 1 1 1 0 0
0 0 1 0 0 0 0

*/