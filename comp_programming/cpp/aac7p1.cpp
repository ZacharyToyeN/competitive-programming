// TMACCs Weekly 2024/09/27, p2
// https://dmoj.ca/problem/aac7p1

// When playing on an extremely large board does the first player always win?
#include <iostream>
using namespace std;

int main() {
    int T, w, h;
    cin >> T;
    for(int t = 0; t < T; t++) {
        bool good = true;
        cin >> w >> h;
        if(w < 4 && h < 4) good = false;
        if(h == 1 && w < 7) good = false; // isn't this the same?
        if(w == 1) good = false; // dammit
        if(good) cout << "good" << endl;
        else cout << "bad" << endl;
    }

    return 0;
}
// You need to just AC more
