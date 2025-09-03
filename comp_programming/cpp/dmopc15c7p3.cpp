// https://dmoj.ca/problem/dmopc15c7p3
// N <= 25 so high time complexity is ok

// cout << setprecision(1);
// no way its nC5
// when N is <= 5 there is only 1 crew that is optimial (take all people)

// oops forgot print statments and cap it at 100%
#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 25 + 4;
int ppl[MN][3];
int lowest;

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int C, S, P, N;
    float best = 0;
    cin >> C >> S >> P >> N;
    for (int i = 0; i < N; i++) {
        cin >> ppl[i][0] >> ppl[i][1] >> ppl[i][2];
    }
    if (N <= 5) {
        float c = 0, s = 0, p = 0;
        for (auto person: ppl) {
            c += person[0];
            s += person[1];
            p += person[2];
        }
        best = min(min(c/C, s/S),(p/P));
        // cout << c << s << p << " " << C << " " << S << " " << P << " " << N  << endl;
        // cout << "c " << (c/(C)) << " S " << (s/(S)) << " P " << (p/(P)) << endl;
    }
    else {
        for (int i = 0; i < N-4; i++) {
            for (int j = i + 1; j < N-3; j++) {
                for (int k = j + 1; k < N-2; k++) {
                    for (int l = k + 1; l < N-1; l++) {
                        for(int m = l + 1; m < N; m++) {
                            float c, s, p, worst;
                            c = ppl[i][0] + ppl[j][0] + ppl[k][0] + ppl[l][0] + ppl[m][0];
                            s = ppl[i][1] + ppl[j][1] + ppl[k][1] + ppl[l][1] + ppl[m][1];
                            p = ppl[i][2] + ppl[j][2] + ppl[k][2] + ppl[l][2] + ppl[m][2];
                            // cout << "c" << c << " s " << s << " p " << p << endl;
                            // cout << i << " " << j << " " << k << " " << l << " " << m << endl;
                            worst = min(min(c/C, s/S),(p/P));
                            if (worst > best) best = worst;
                        }
                    }
                }
            }
        }
    }
    cout << fixed << setprecision(1) << min(best*100,(float)100) << endl;


    return 0;
}
// You need to just AC more (this is now free motivation)

/*
100 100 100
7
0 5 0
3 0 2
1 1 1
10 0 0
3 4 3
3 2 4
0 0 4
*/