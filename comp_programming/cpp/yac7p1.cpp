// // test for all odd

// #include <bits/stdc++.h>
// #define ll long long
// // #define int long long
// #define endl "\n"
// #define pb(x) push_back(x)
// #define mp(x, y) make_pair(x, y)
// using namespace std;
// const int INF = 0x3f3f3f3f;
// const ll INFL = 0x3f3f3f3f3f3f3f3f;
// const int MN = 0;

// int main() {
//     cin.sync_with_stdio(0); cin.tie(0);
//     int N, tot = 0, page = 1;
//     cin >> N;
//     for (int i = 0; i < N; i++) {
//         int a;
//         cin >> a;
//         tot += a / 2;
//     }
//     cout << tot << endl;
//     for (int i = 0; i < N; i++ ){
//         cout << i+1;
//         if (i != N-1)cout << " ";
//         else cout << endl;
//     }

//     return 0;
// }
// // You need to just AC more (this is now free motivation)






















// https://dmoj.ca/problem/yac7p1

// odd numbers should be beside each other
// even numbesr should be beside each other
// try to start with a odd number

// NlogN or less time . . . . a sort?
// have a pair list of even and a pair list of odd
// then put 1 odd if possible, all of the even, all of the odd
// inconvenience is (page amount-1) / 2 ?
 
// Possible problems:
// FRICK 10^14 long long
// idk wrong order
// Not calculating even pages correctly

// what was I doing? removed 2 characters +1
// I swear minor oversights :(

#include <bits/stdc++.h>
#define ll long long
#define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 1e6 + 6;

int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, tot = 0, page = 1;
    queue<pair<int, int>> evens, odds;
    vector<int> output;
    cin >> N;
    for (int i = 0; i < N; i++) {
        int a;
        cin >> a;
        if (a % 2 == 0) evens.push({a, i});
        else odds.push({a, i});
    }

    if (odds.size()) {
        tot += (odds.front().first) / 2;
        page += odds.front().first;
        output.pb(odds.front().second);
        odds.pop();
    }

    while(evens.size()) {
        if (page % 2 == 0) tot += (evens.front().first) / 2 - 1;
        else tot += (evens.front().first) / 2;
        page += evens.front().first;
        output.pb(evens.front().second);
        evens.pop();
    }

    while (odds.size()) {
        tot += odds.front().first / 2;
        page += odds.front().first;
        output.pb(odds.front().second);
        odds.pop();
    }

    cout << tot << endl;
    for (int i = 0; i < (int)output.size(); i++) {
        cout << output[i] + 1;
        if (i != (int)output.size() - 1) cout << " ";
    }
    cout << endl;
    return 0;
}
// You need to just AC more (this is now free motivation)

/*
5
7 9 11 3 5


7
3 2 3 4 3 4 3

output: 6
order page: 3 2 4 4 3 3 3
Total     : 1 1 2 3 4 5 6
but
3 3 3 2 4 4 3
1 2 3 3 4 5 6


4
4 1 1 6

x  1
2  3
4  5
6  7
8  9
10 11
12 13

*/