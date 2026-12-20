// https://dmoj.ca/problem/ccc22s2

// what difference does fast input make on a problem that doesnt need it?
#include <iostream>
#include <unordered_map>
#include <string>

using namespace std;
const int MN = 1e5 + 5;

unordered_map<string, int> groupNum;
pair<string, string> together[MN], separate[MN];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int X, Y, G, ans = 0;
    cin >> X;
    for(int i = 0; i < X; i++) {
        string a, b;
        cin >> a >> b;
        together[i] = make_pair(a, b);
    }

    cin >> Y;
    for(int i = 0; i < Y; i++) {
        string a, b;
        cin >> a >> b;
        separate[i] = make_pair(a, b);
    }

    cin >> G;
    for(int i = 0; i < G; i++) {
        string a, b, c;
        cin >> a >> b >> c;
        groupNum[a] = i;
        groupNum[b] = i;
        groupNum[c] = i;
    }

    for(int i = 0; i < X; i++) if(groupNum[together[i].first] != groupNum[together[i].second]) ans++;
    for(int i = 0; i < Y; i++) if(groupNum[separate[i].first] == groupNum[separate[i].second]) ans++;

    cout << ans << endl;
    return 0;
}