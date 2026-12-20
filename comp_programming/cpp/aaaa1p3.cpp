// https://dmoj.ca/problem/aaaa1p3

// p1 find peaks and valleys, then queue it, on valley islands + 1, on peaks islands - 1.

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MOVES[4][2] = {{0,1},{0,-1},{1,0},{-1,0}};
const int MN = 2e5+5;
const int MOD = 1e9 + 7;
int peaks[MN], valleys[MN], arr[MN];


int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int T;
    cin >> T;
    if(T == 1) {
        int N, np = 0, nv = 0, h=0;
        cin >> N;
        for(int i = 0; i < N; i++) {
            cin >> arr[i];
            h=max(arr[i],h);
        }
        for(int i = 1; i < N-1; i++) {
            if(arr[i] > arr[i+1] && arr[i] > arr[i-1]) {
                peaks[np] = arr[i];
                np++;
            }
            if(arr[i] < arr[i+1] && arr[i] < arr[i-1]) {
                valleys[nv] = arr[i];
                nv++;
            }
        }
        if(N != 1 && arr[0] > arr[1]) {
            peaks[np] = arr[0];
            np++;
        }
        if(N > 2 && arr[N-1] > arr[N-2]) {
            peaks[np] = arr[N-1];
            np++;
        }

        sort(peaks,peaks+np);
        sort(valleys,valleys+nv);
        valleys[nv]=-1;
        peaks[np]=-1;
        int ils = 1, v=0, p=0;
        for(int i = 0; i < N; i++) {
            while(v < nv && valleys[v] == i) {
                ils++;
                v++;
            }
            while(p < np && peaks[p] == i) {
                ils--;
                p++;
            }
            if(i >= h) ils = 0;
            cout << ils << " ";
        }
        cout << endl;
        for(int i = 0; i < np; i++) cout << peaks[i] << " ";
        cout << endl;
        for(int i = 0; i < nv; i++) cout << valleys[i] << " ";
        cout << endl;
    }
    return 0;
}
// You need to just AC more

/*
1
5
1 3 3 2 1

1
7
3 3 3 4 3 3 3
*/