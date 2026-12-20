// https://dmoj.ca/problem/aaaa1p1
// adding odd flips the parity
// multiplying by odd does nothing
// adding even does nothing
// multiplying by even makes it even

// steven first and wins on odd Ns
// todd wins on even number of odds
// oddx2 -> oddx4
// todd loses on oddx4, evenx2 and loses on oddx3, evenx3, but wins oddx5, evenx3?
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
const int MN = 1e6+4;
const int MOD = 1e9 + 7;
int arr[MN];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, a, odd = 0, even = 0;
    cin >> N;
    for(int i = 0; i < N; i++) {
        cin >> a;
        if(a%2) odd++;
        else even++;
    }
    if(odd % 2 == 0 & odd & N % 2 == 0) cout << "Todd" << endl; // forgot about no odds and N must be even 
    else if(odd >= even+2 & N % 2 == 0) cout << "Todd" << endl; // this works too, they each cancel odds and evens and reduce down to case above
    else cout << "Steven" << endl;

    return 0;
}
// You need to just AC more