// I'm gonna drop my rating so far
// https://dmoj.ca/problem/bts24p2

// brute force for task 1??
// this is supposed to be done in O(NK) time?

#include <bits/stdc++.h>
#define ll long long
#define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 3e6 + 4;
const int MOD = 1e9 + 7;

int d[MN];
int order[(int)1e5 + 5];
bool done[(int)1e5 + 5];
int ans[(int)1e5 + 5];

int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, K;
    cin >> N >> K;
    for(int i = 0; i < N; i++) {
        int a;
        cin >> a;
        order[a-1] = i;
    }
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < K; j++) {
            cin >> d[order[i] * K + j];
        }
    }
    // cout << endl << endl;
    // for(int i = 0; i < N; i++) {
    //     for(int j = 0; j < K; j++) {
    //         cout << d[i * K + j] << " " ;
    //     }
    //     cout << endl;
    // }

    int counter = 0;
    bool fail = false;
    for(int i = 1; i < N-1; i++) {
        for(int j = K-1; j >= 0; j--) {
            if(d[(i-1)*K + j] < d[i*K + j]) {
                if(!done[j]) {
                    done[j] = true;
                    ans[counter] = j;
                    counter++;
                }
            }
        }
        for(int j = 0; j < counter; j++) {
            if((i-1)*K+ans[j] < i*K+ans[j]) fail = true;
        }
        cout << fail << endl;
        if(fail) break;
    }

    if(1==0) cout << "-1";
    else {
        for(int i = 0; i < K; i++) cout << ans[i] << " ";
    }
    cout << endl;

    return 0;
}
