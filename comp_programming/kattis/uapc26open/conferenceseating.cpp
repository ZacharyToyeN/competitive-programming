// https://uapc26.kattis.com/contests/uapc26open/problems/conferenceseating
// which chair goes where doesn't matter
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
const int MN = 1003;
const int MOD = 1e9 + 7;

int arr[MN][2], arr2[MN][2], cons[MN][2];

int dis(int x, int y, int x2, int y2) {
    return abs(x2-x) + abs(y2-y);
}

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N;
    string a, b;
    cin >> N;
    cin >> a >> b;
    for(int i = 0; i < N; i++) arr[i][0] = a[i];
    for(int i = 0; i < N; i++) arr[i][1] = b[i];
    cin >> a >> b;
    for(int i = 0; i < N; i++) arr2[i][0] = a[i];
    for(int i = 0; i < N; i++) arr2[i][1] = b[i];

    for(int i = 0; i < N; i++) cons[i][0] = 0;
    for(int i = 0; i < N; i++) cons[i][1] = 0;
    int ans = 0;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < 2; j++) {
            if(arr[i][j] == '1') {
                cout << i << " " << j << endl;
                for(int i2 = 0; i2 < N; i2++) {
                    for(int j2 = 0; j2 < 2; j2++) {
                        if(arr2[i2][j2] == '1' && cons[i2][j2] == 0) {
                            
                            cons[i2][j2] = 1;
                            ans += dis(i, j, i2, j2);
                        }
                    }
                }
            }
        }
    }
    cout << ans << endl;




    return 0;
}
// You need to just AC more