// https://dmoj.ca/problem/dmopc14c3p3
// lower bound binary search?
// it's just becoming math. . . slowly

// or maybe just wrong algorithm
// It can be O(N^2) ?
#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 500 + 5;

pair<int, int> vet[MN];
bool myfunction (pair<int, int> i,pair<int, int> j) { return (i.first<j.first); }

string name[MN];
int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int Q, N;
    string tname;
    cin >> N;
    for (int i = 1; i <= N; i++ ) {
        cin >> name[i] >> vet[i].first;
        vet[i].second = i;
    }
    sort(vet, vet + (sizeof(vet) / sizeof(vet[0]) / MN * (N + 1)));
    cin >> Q;
    for (int i = 0; i < Q; i++) {
        int s, adapt;
        cin >> s >> adapt; // just 1 thing
        auto ans = lower_bound(vet, vet + N, make_pair(s - 1, 0)); // upper_bound is cool
        // cout << "Returned " << ans->first << " " << ans ->second << endl;
        if (ans->first > adapt + s || ans->second > N || ans->second == 0) cout << "No suitable teacher!" << endl;
        else cout << name[ans->second] << endl;
    }
    // for (int i = 0; i < MN; i++ ){
    //     if (vet[i].first != 0 || vet[i].second != 0) cout << "At index " << i << ": "<< vet[i].first << " " << vet[i].second << endl;
    // }

    return 0;
}