// https://dmoj.ca/problem/bts18p6
// Complete the square?
// Convert to vertex form, then shift over?
// a(x^2+u*x+c/a)
// a((x+u/2 - y)^2+c/a-(u/2)^2)
// ax^2 + (b-2y)x -by + ay^2 + c

#include <iostream>
typedef long long ll;
using namespace std;
const int MN = 1e5+4;

double la[MN], lb[MN], lc[MN];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, T;
    cin >> N >> T;
    for(int i = 0; i < N; i++) {
        double a, b, c;
        int l, r;
        cin >> l >> r >> a >> b >> c;
        double shift = l-1;

        la[l-1] += a;
        la[r] -= a;
        // cout << a << " " << b-2*shift*a << " " << -b*shift+shift*shift*a+c << " " << endl;
        if(shift) {
            if(a) {
                lb[l-1] += b-2*shift*a;
                lb[r] -= b-2*shift*a;
                lc[l-1] += -b*shift+a*shift*shift+c;
                lc[r] -= -b*shift+a*shift*shift+c;
            }
            else if(b) {
                lb[l-1] += b;
                lb[r] -= b;
                lc[l-1] += c-b*shift;
                lc[r] -= c-b*shift;
            }
            else {
                lc[l-1] += c;
                lc[r] -= c;
            }
        }
        else {
            lb[l-1] += b;
            lb[r] -= b;
            lc[l-1] += c;
            lc[r] -= c;
        }
    }
    double a = 0, b = 0, c = 0, tot = 0;
    for(int i = 0; i < T; i++) {
        a += la[i];
        b += lb[i];
        c += lc[i];

        // cout << endl << a << "x^2 + " << b << "x + " << c << endl;
        cout << (ll)(a*i*i + b*i + c) << " ";
    }
    cout << endl;

    // cout << endl << "vars" <<endl;
    // for(int i = 0; i <= T; i++) {cout << la[i] << " ";}; cout << endl;
    // for(int i = 0; i <= T; i++) {cout << lb[i] << " ";}; cout << endl;
    // for(int i = 0; i <= T; i++) {cout << lc[i] << " ";}; cout << endl;
    return 0;
}
// You need to just AC more


/*
Ok I need to break it


5 10
1 10 2 5 7
1 1 -3 5 2
1 1 2 -5 8
4 9 43 -20 0
1 1 325 12 354634545



*/