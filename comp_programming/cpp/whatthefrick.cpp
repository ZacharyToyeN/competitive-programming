// why can't i do any subtasks, this is so sad :(
// wait they stay in the park from minutes 1 to M

#include <bits/stdc++.h>
// #define ll long long
#define int long long
#define endl "\n"
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 1e6 + 2;

int32_t main () {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, M, K;

    cin >> N >> M >> K;
    int last = 0, current = 0;
    cin >> current;
    int highest = current ; // should be -1 right???
    for (int i = 1; i < N; i++) {
        last = current;
        cin >> current;
        if ((current - last) > highest) highest = current - last;
    }
    if((M - current) > highest) highest = M - current + 1;
    cout << highest - 1 << endl;

    return 0;
}




// // should have read better. . .

// #include <bits/stdc++.h>
// #define ll long long
// // #define int long long
// #define endl "\n"
// using namespace std;

// const int INF = 0x3f3f3f3f;
// const int MN = 0;  // .

// int main () {
//     cin.sync_with_stdio(0); cin.tie(0);
//     int N, D;
//     cin >> N >> D;
//     int longest = 1, cur = 1;
//     int last, next;
//     cin >> last;
//     for(int i = 0; i < N; i ++) {
//         cin >> next;
//         if (next - last == 1) cur ++;
//         else cur = 1;
//         if (cur > longest) longest = cur;
//         last = next;
//     }
//     cout << longest << endl;
//     return 0;
// }
// /*
// 6 1
// 1 2 5 6 7 8

// */





// // why can't i do any subtasks
// // wait they stay in the park from minutes 1 to M

// #include <bits/stdc++.h>
// // #define ll long long
// #define int long long
// #define endl "\n"
// using namespace std;

// const int INF = 0x3f3f3f3f;
// const int MN = 1e6 + 2;

// int32_t main () {
//     cin.sync_with_stdio(0); cin.tie(0);
//     int N, M, K;

//     cin >> N >> M >> K;
//     int last = 0, current = 0;
//     cin >> current;
//     int highest = current ; // should be -1 right???
//     for (int i = 1; i < N; i++) {
//         last = current;
//         cin >> current;
//         if ((current - last) > highest) highest = current - last;
//     }
//     if((M - current) > highest) highest = M - current;
//     cout << highest - 1 << endl;

//     return 0;
// }

// /*
// 5 3000000000000 0
// 9 9 10 16 2000000000000


// 3 20 0
// 10 11 15

// 2 10 0
// 7 8

// */
