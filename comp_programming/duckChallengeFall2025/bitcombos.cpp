// https://dmoj.ca/problem/bitcombos
// AND fixes all 1 bits
// OR fixes all 0 bits 
// NAND fixes fixes to a 1 (if bit is 0)
// NOR fixes fixes to a 0 (if bit is 1)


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
const int MN = 65;
const int MOD = 1e9 + 7;

int one[MN], zero[MN];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N;
    cin >> N;
    for(int i = 0; i < N; i++) {
        string s;
        int a, b;
        cin >> s >> a >> b;
        if(s == "AND") {
            
        }
        else if(s == "OR") {

        }
        else if(s == "NOR") {

        }
        else if(s == "NAND") {
        }
    }

    return 0;
}
// You need to just AC more