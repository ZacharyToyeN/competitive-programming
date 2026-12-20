// https://dmoj.ca/problem/uhcc1p5
// I should solve every problem . . . (I'm not going to D: )

// O(N^3) sub 1? probably wrong
// probabaly now O(M^3 + N^3) instead of O(MN^3) ??

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 403; // this needs to be 5e4 ??

int arr[MN][MN];
double dist[MN][MN];
int N, M;

double man(int a, int b) {
    double tot = 0;
    for(int i = 0; i < M; i++) {
        tot += pow(arr[a][i] - arr[b][i], 2);
    }
    return sqrt(tot);
}

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    for(int i = 0; i < MN; i++) {
        for(int j = 0; j < MN; j++) {
            dist[i][j] = -1;
        }
    }
    cin >> N >> M;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            cin >> arr[i][j];
        }
    }
    int ans = 0;
    for(int i = 0; i < N-2; i++) {
        for(int j = i+1; j < N-1; j++) {
            for(int k = j+1; k < N; k++) {
                double v1, v2, v3;
                if(dist[i][j] != -1) v1 = dist[i][j];
                else {
                    v1 = man(i, j);
                    dist[j][i] = v1;
                    dist[i][j] = v1;
                }
                if(dist[j][k] != -1) v2 = dist[j][k];
                else {
                    v2 = man(j, k);
                    dist[j][k] = v2;
                    dist[k][j] = v2;
                }
                if(dist[i][k] != -1) v3 = dist[i][k];
                else {
                    v3 = man(i, k);
                    dist[i][k] = v3;
                    dist[k][i] = v3;
                }
                // cout << v1 << " " << v2 << " " << v3 << endl;
                // cout << man(i, j) << " " << man(j, k) <<  " " << man(i, k) << endl;
                if(v1 == v2 && v1 == v3 && v2 == v3) {
                    ans++;
                }
            }
        }
    }
    cout << ans << endl;


    return 0;
}
// You need to just AC more