// https://dmoj.ca/problem/tcc1p1
// Practice for the ccc, no outside code

//  after making any number of moves.
// oh
#include <bits/stdc++.h>

using namespace std;
const int MN = 1e6 +6;
int no[MN];
int main() {
    cin.sync_with_stdio(0);
    cin.tie(0);

    int N, yes =0;
    cin >> N;
    for(int i = 0; i < N; i++) {
        char a;
        cin >> a;
        if(a == 'Y') yes++;
        else {
            no[i]++;
        }
    }
    int good = false;
    for(int i = 0; i < N; i++) {
        if(yes > i) {
            yes += no[i];
        }
        if(yes*2 > N) {
            good = true;
            break;
        }
    }

    if(good) cout <<"YES" << endl;
    else cout << "NO" << endl;


    return 0;
}