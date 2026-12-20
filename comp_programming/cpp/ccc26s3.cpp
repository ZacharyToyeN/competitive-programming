// https://dmoj.ca/problem/ccc26s3
// even parity ig? + extra check for if n=2,n=3
// otherwise always possible
// alice takes 1 even or 2 odd
// bob takes 1 even or 2 odd
// gcd=2

#include <bits/stdc++.h>
#define ll long long
#define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MOVES[4][2] = {{0,1},{0,-1},{1,0},{-1,0}};
const int MN = 1e5+5;
const int MOD = 1e9 + 7;

int evens[MN], odds[MN];

int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N;
    cin >> N;
    if(N == 2) {
        int a,b;
        cin >> a >> b;
        if(gcd(a,b) > 1) cout << "YES\n1 1\n1\n2\n";
        else cout << "NO\n";
    }
    else if(N == 3) {
        int a,b,c;
        cin >> a >> b >> c;
        if(gcd(a+b,c) > 1) cout << "YES\n2 1\n1 2\n3\n";
        else if(gcd(a+c,b) > 1) cout << "YES\n2 1\n1 3\n2\n";
        else if(gcd(b+c,a) > 1) cout << "YES\n2 1\n2 3\n1\n";
        else if(gcd(a,b) > 1) cout << "YES\n1 1\n1\n2\n";
        else if(gcd(a,c) > 1) cout << "YES\n1 1\n1\n3\n";
        else if(gcd(c,b) > 1) cout << "YES\n1 1\n3\n2\n";
        else cout << "NO\n";
    }
    else {
        int e = 0, o = 0;
        bool alt=false;
        for(int i = 0; i < N; i++) {
            int a;
            cin >> a;
            if(a==-1) alt = true;
            else if(a%2==0) {
                evens[e]=(i+1);
                e++;
            }
            else if(a%2==1) {
                odds[o]=(i+1);
                o++;
            }
        }
        if(!alt) {
            if(e >= 2) {
                cout << "YES\n1 1\n" << evens[0] << "\n" << evens[1] << "\n";
            }
            else if (e==1){
                cout << "YES\n2 1\n" << odds[0] << " " << odds[1] << "\n" << evens[0] << "\n";
            }
            else {
                cout << "YES\n2 2\n" << odds[0] << " " << odds[1] << "\n" << odds[2] << " " << odds[3] << "\n";
            }
        }
        else {
            cout << "100\n";
            int place = 1, g = 25;
            for(int i = 0; i < 100; i++) {
                cout << g << " " << g << "\n";
                for(int j = 0; j < g; j++) {
                    cout << place+j;
                    if(j != g-1) cout << " ";
                }
                cout << "\n";
                for(int j = 0; j < g; j++) {
                    cout << place+j+g;
                    if(j != g-1) cout << " ";
                }
                cout << "\n";
                place += g*2;
            }
        }
    }

    return 0;
}
// You need to just AC more