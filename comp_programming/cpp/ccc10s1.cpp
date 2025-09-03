// https://dmoj.ca/problem/ccc10s1
// back to the basics

#include <iostream>
#include <string>
using namespace std;

int main() {
    cin.sync_with_stdio(0);
    cin.tie(0);
    int h = 0, h2 = 0, N;
    string n = "", n2 = "";
    cin >> N;
    for (int i = 0; i < N; i++) {
        string name;
        int a, b, c;
        cin >> name >> a >> b >> c;
        int tot = a * 2 + b * 3 + c;
        if (tot > h || tot == h && name.compare(n) < 0) {
            if (h > h2 || h == h2 && n.compare(n2) < 0) {
                h2 = h;
                n2 = n;
            }
            h = tot;
            n = name;
        }
        else if (tot > h2 || tot == h2 && name.compare(n2) < 0) {
            h2 = tot;
            n2 = name;
        }
    }
    if (N == 1) cout << n << endl;
    else cout << n << endl << n2 << endl;
    return 0;
}