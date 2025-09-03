// https://dmoj.ca/contest/mccc6j2
// Practice for ics4u exam

#include <bits/stdc++.h>

using namespace std;

double rate(double a, double b, double k, double s) {
    // cout << 1/(pow(10,(b-a)/400)+1) << " * "  << k << endl;
    return a + (s - 1/(pow(10,(b-a)/400)+1)) * k;
}

int main() {
    int N, K;
    double a, b;
    string outcomes;
    cin >> N >> a >> b >> K;
    cin >> outcomes;
    for(int i = 0; i < N; i++) {
        // cout << "i " << i << endl;
        double c, d;
        if(outcomes[i] == 'T') {
            c = rate(a, b, K, 0.5);
            d = rate(b, a, K, 0.5);
        }
        else if(outcomes[i] == 'W') {
            c = rate(a, b, K, 1);
            d = rate(b, a, K, 0);
        }
        else if(outcomes[i] == 'L') {
            c = rate(a, b, K, 0);
            d = rate(b, a, K, 1);
        }
        a = c;
        b = d;
        cout << fixed << a << " " << b << endl;
    }


    return 0;
}
// You need to just AC more

/*
9 1000 1000 40
TTTWWWLLL
*/