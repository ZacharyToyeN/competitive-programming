// TMACCs Weekly 2024/09/20, p2
// https://dmoj.ca/problem/bfs19p1
#include <iostream>
using namespace std;

int main() {
    int N, M;
    int ans = -1, tot = -1;
    cin >> N >> M;
    for(int i = 0; i < N; i++) {
        int t = 0;
        for(int j = 0; j < M; j++) {
            int a;
            cin >> a;
            if(a != 1 && a != 10) t++;
        }
        if(t > tot) {
            ans = i+1;
            tot = t;
        }
    }
    cout << ans << endl;

    return 0;
}
// You need to just AC more
