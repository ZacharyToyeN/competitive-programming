// https://codeforces.com/contest/2167/problem/B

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
const int MN = 30;
const int MOD = 1e9 + 7;
int arr[MN];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int n, f;
    string a, b;
    cin >> n;
    for(int N = 0; N < n; N++) {
        bool good = true;
        for(int i = 0; i < MN; i++) arr[i] = 0;
        cin >> f >> a >> b;
        for(int i = 0; i < a.length(); i++) arr[a[i]-'a']++;
        for(int i = 0; i < b.length(); i++) {
            if(arr[b[i]-'a']) arr[b[i]-'a']--;
            else {
                good=false;
                break;
            }
        }
        if(good) cout << "YES\n";
        else cout << "NO\n";
    }

    return 0;
}
// You need to just AC more