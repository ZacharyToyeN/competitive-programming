// https://codeforces.com/contest/1807/problem/C

#include <bits/stdc++.h>
#define ll long long
using namespace std;

const int INF = 0x3f3f3f3f;
// const int MN = 0;
unordered_map<char, int> umap;
int main () {
    cin.sync_with_stdio(0); cin.tie(0);
    int N;
    cin >> N;
    for (int z = 0; z < N; z++) {
        umap.clear();
        bool failure = false;
        int lens;
        string magic;
        cin >> lens; cin >> magic;
        int type = 0;
        for(int i = 0; i < magic.length(); i++) {
            bool shouldInsert = true;
            for (auto character : umap) { // check if in dict
                if (magic[i] == character.first) {
                    shouldInsert = false;
                    if (abs(i - character.second) % 2 == 1) {
                        failure = true;
                    }
                }
            }
            if (shouldInsert) umap[magic[i]] = i;
            if (failure) break;
        }
        if (failure) cout << "NO\n";
        else cout << "YES\n";

    }
    return 0;
}