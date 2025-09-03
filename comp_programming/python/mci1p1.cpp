// TMACCs Weekly 2024/09/20, p1
// https://dmoj.ca/problem/mci1p1
#include <iostream>
using namespace std;

int main() {
    int a, b;
    cin >> a >> b;
    for(int i = 1; i <= a; i++) {
        if(b%i == 0 && b/(float)i + i == a) {
            cout << i << " " << b/i << endl;
            break;
        }
    }

    return 0;
}
// You need to just AC more
