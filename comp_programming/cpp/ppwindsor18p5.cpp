// https://dmoj.ca/problem/ppwindsor18p5
// Ones take up 9, tens take up 90 * 2, hundreds take up 900 * 3.....
// y % x = which digit of the number it is
// y / x = which number it is
// after getting how many digits long the num is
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
const int MN = 0;
const int MOD = 1e9 + 7;

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int n;
    cin >> n;
    for (int i = 1; i <= 8; i++) {
        if (9*pow(10, i-1)*i < n) n -= 9*pow(10, i-1)*i;
        else { // The number has i digits.
            cout << to_string(pow(10,i-1)+(n-1)/i)[(n-1)%i] << endl;
            break;
        }
    }
    return 0;
}
// You need to just AC more
