// https://dmoj.ca/problem/ccc24s3
// I'm just a failure


#include <bits/stdc++.h>
using namespace std;

const int MN = 3e5;
const int INF = 0x3f3f3f3f;

int a[MN], b[MN];
vector<pair<int, int>> ansl, ansr;

int main() {
    int N;
    cin >> N;
    a[0] = INF;
    b[0] = INF;
    for(int i = 1; i <= N; i++) cin >> a[i];
    for(int i = 1; i <= N; i++) cin >> b[i];
    N+=2;
    a[N-1] = INF;
    b[N-1] = INF;

    int place = 0;
    for(int i = 0; i < N; i++) {
        if(b[place] != a[i]) continue;
        while (place < N) {
            place++;
            if(b[place] != a[i]) break;
        }
        if(place == N) break;
    }
    if(place != N) {
        cout << "NO" << endl;
        return 0;
    }


    // Hopefully always possible?
    // Tracking the range
    int i = -1, j = 0;
    while(i != N-1 && j != N-1) {
        i++;
        // cout << i << " " << j << endl;
        while (b[j] == a[i]) {
            if(j == N-1) break;
            j++;
            // cout << "inc j " << j << endl;
            continue;
        }
        if(j-1 > i && j-1 >= 0) ansl.push_back({i, j-1});
        // cout << "Here " <<i << " " << j << endl;

    }


    i = N;
    j = N-1;
    while(i != 0 && j != 0) {
        i--;
        while (b[j] == a[i]) {
            if(j == 0) break;
            j--;
            continue;
        }
        if(j+1 < i && j+1 < N) ansr.push_back({j+1, i});
    }
    /*
    6
    2 1 3 3 3 3
    1 1 1 1 1 3
              i
            j
    */


    cout << "YES" << endl << ansl.size() + ansr.size() << endl;
    for(int i = ansl.size()-1; i >= 0; i--) cout << "R " << ansl[i].first-1 << " " << ansl[i].second-1 << endl;
    for(int i = ansr.size()-1; i >= 0; i--) cout << "L " << ansr[i].first-1 << " " << ansr[i].second-1 << endl;



    return 0;
}
// You need to just AC more


/*
4
3 1 2 4
3 1 1 4
i=1
j=3

5
3 1 2 4 5
3 1 1 1 1

9
2 1 3 3 3 3 1 3 9
1 1 1 1 1 3 3 1 3
i
j

*/

//