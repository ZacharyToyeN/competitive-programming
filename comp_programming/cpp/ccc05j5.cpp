// https://dmoj.ca/problem/ccc05j5


// There must be nothing, B or N before a B
// There must be nothing, S, or N after a S
// There must be the same number of Bs are Ss
// There can only be N + 1 As

#include <bits/stdc++.h>
using namespace std;

bool isMonkey(string s) {
    if ((s.size() == 1 && s != "A") || s.size() == 0) return false;
    if (s == "A") return true;

    int cont = 0;
    bool isSplit = false;
    for (int i = 0; i < s.size(); i++) {
        if(s[i] == 'B') {
            if(i != 0) {
                if(s[i - 1] != 'B' && s[i - 1] != 'N') return false;
            }
            cont++;
        }
        if(s[i] == 'S') {
            if(i != s.size() - 1) {
                if(s[i + 1] != 'S' && s[i + 1] != 'N') return false;
            }
            cont--;
        }
        if(s[i] == 'N') {
            if(cont < 0) return false; // S before a B
            if(cont == 0) { // not in a B. . . . S
                if(s.substr(0, i).size() == 0 || s.substr(i + 1, s.size()-i).size() == 0) return false; // nothing on 1 side, N seperates words if there is no word on 1 side then its invalid?
                isSplit = true;
                return isMonkey(s.substr(0, i)) && isMonkey(s.substr(i + 1, s.size()-i));
            }
        }

    }
    if(!isSplit) {
        for (int i = 0; i < s.size(); i++) {
            if (s.at(i) == 'B') {
                for(int j = s.size() - 1; j > 0; j--) {
                    if (s.at(j) == 'S') {
                        return isMonkey(s.substr(i + 1, j-i - 1)); // non-inclusive both sides
                    }
                }
            }
            if(s.at(i) == 'N') {
                return isMonkey(s.substr(0, i)) && isMonkey(s.substr(i + 1, s.size()-i));
            }
        }
    }

    return false;
}


int main() {
    cin.sync_with_stdio(0);
    cin.tie(0);

    string s = "";
    while(s != "X") {
        cin >> s;
        if(s == "X") continue;
        if (isMonkey(s)) cout << "YES" << endl;
        else cout << "NO" << endl;
    }

    return 0;
}