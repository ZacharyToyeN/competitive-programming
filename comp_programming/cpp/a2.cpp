// TMACCs Weekly 2024/09/27, p1
// https://dmoj.ca/problem/a2

// The lazy way
#include <string>
#include <iostream>
using namespace std;

int main() {
    string s = "ab";
    cout << "Ready" << endl;
    while(s[0] != ' ' || s[1] != ' ') {
        getline(cin, s);
        if(s[0] == ' ' && s[1] == ' ') break;
        if(s[0] == 'p' && s[1] == 'q' ||
            s[0] == 'q' && s[1] == 'p' ||
            s[0] == 'b' && s[1] == 'd' ||
            s[0] == 'd' && s[1] == 'b') {
            cout << "Mirrored pair" << endl;
        }
        else cout << "Ordinary pair" << endl;
    }

    return 0;
}
// You need to just AC more
