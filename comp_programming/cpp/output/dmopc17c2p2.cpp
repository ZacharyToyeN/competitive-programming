// TMACCs Weekly 2024/10/04, p2
// https://dmoj.ca/problem/dmopc17c2p2

#include <iostream>
#include <string>
#include <queue>
using namespace std;

int main() {
    string s;
    getline(cin, s);
    queue<char> qu;
    for(int i = 0; i < (int)s.length(); i++) {
        if(!qu.empty()) {
            if(qu.front() != s[i]) qu.pop();
            else qu.push(s[i]);
        }
        else qu.push(s[i]);
    }

    int c = 0;
    while(!qu.empty()) {
        qu.pop();
        c++;
    }

    if(c == 0 || c == 2) cout << "YES" << endl;
    else cout << "NO" << endl;

    return 0;
}
// You need to just AC more

// ))))()((((