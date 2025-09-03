// TMACCs Weekly 2024/10/04, p1
// https://dmoj.ca/problem/mwc15c8p1

#include <iostream>
using namespace std;

const int MN = 1e5;
bool a[MN];

int main() {
    int N;
    cin >> N;
    for(int i = 0; i < N-1; i++) {
        int p;
        cin >> p;
        a[p] = true;
    }
    for(int i = 1; i <= N; i++) {
        if(!a[i]) cout << i << endl;
    }

    return 0;
}
// You need to just AC more
