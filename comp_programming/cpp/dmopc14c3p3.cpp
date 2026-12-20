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

pair<int, int> vet[MN]; // value, idx

string name[MN];
int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int Q, N;
    string tname;
    cin >> N;
    for (int i = 0; i < N; i++ ) {
        cin >> name[i] >> vet[i].first;
        vet[i].second = i;
    }
    stable_sort(vet, vet + N);
    // for(int i = 0; i < N; i++) cout << vet[i].first << " " << vet[i].second << " " << name[vet[i].second] << endl;

    cin >> Q;
    for (int i = 0; i < Q; i++) {
        int s, adapt;
        cin >> s >> adapt; // just 1 thing
        auto ans = lower_bound(vet, vet + N, make_pair(s, 0)); // lower_bound is cool
        // cout << ans->first << " " << ans->second << endl;
        // cout << "Returned " << ans->first << " " << ans->second << endl;
        // cout << "hi " <<ans-vet << endl;
        if (ans->first > adapt + s) cout << "No suitable teacher!" << endl;
        else cout << name[ans->second] << endl;
        // else {
        //     int best = ans-vet, ctr = ans-vet;
        //     while(ctr < N && vet[ctr].first <= adapt + s) {
        //         // cout << "look at " << ctr << " " <<  vet[ctr].first << " " <<  vet[ctr].second << endl;
        //         if(vet[ctr].second < vet[best].second) best = ctr;
        //         ctr++;
        //     }
        //     cout << name[vet[best].second] << endl;
        // }
    }
    // for (int i = 0; i < MN; i++ ){
    //     if (vet[i].first != 0 || vet[i].second != 0) cout << "At index " << i << ": "<< vet[i].first << " " << vet[i].second << endl;
    // }

    return 0;
}
/*
7
TiramiA 500
Kanie 1000
Moffle 800
Sento 950
Tirami 500
Macaron 550
TiramiB 500
3
930 20
400 150
790 15


5
me 202
Muse 203
Sylphy 202
Koboli 202
Salama 999
4
200 1
200 3
204 999
203 999
*/