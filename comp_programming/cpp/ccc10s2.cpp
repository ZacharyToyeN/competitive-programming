// https://dmoj.ca/problem/ccc10s2

// merry christmas i was too lazy to do advent of code :(

#include <iostream>
#include <string>
using namespace std;

int main() {
    int N, l = 0, r = 1;
    string bin[25];
    string key[25];
    cin >> N;
    for (int i = 0; i < N; i++) {
        cin >> key[i] >> bin[i];
    }
    string code;
    cin >> code;
    while(r <= code.length()) {
        bool found = false;
        for(int i = 0; i < N; i++) {
            if(code.substr(l, r - l) == bin[i]) {
                cout << key[i];
                l = r;
                r++;
                found = true;
            }
        }
        if(!found) r++;
    }
    cout << endl;

    return 0;
}