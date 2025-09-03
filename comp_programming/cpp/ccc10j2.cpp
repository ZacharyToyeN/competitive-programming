// https://dmoj.ca/problem/ccc10j2
#include <bits/stdc++.h>
using namespace std;
// wow cpp is like python for this question
int main() {
    int a, b, c, d, s;
    int tot_a = 0;
    int tot_b = 0;
    cin >> a >> b >> c >> d >> s; // does this work?
    tot_a += (s / (a + b)) * (a - b); // main part
    tot_b += (s / (c + d)) * (c - d); // int divsion, I think

    // side part, steps forward
    tot_a += s % (a + b);
    cout << "wtf " << s % (a + b) << tot_a << endl;
    if ((s % (a + b)) > a) // step backwards
        tot_a -= (s % (a + b)) - a;

    tot_b += s % (c + d);
    if ((s % (c + d)) > c) // step backwards
        tot_b -= (s % (c + d)) - c;

    if (tot_a > tot_b) printf("Nikky\n");
    else if (tot_b > tot_a) printf("Byron\n");
    else printf("Tied\n");

    return 0;
}