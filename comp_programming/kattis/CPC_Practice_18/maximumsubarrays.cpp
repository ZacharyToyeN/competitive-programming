// https://open.kattis.com/contests/zuzbvy/problems/maximumsubarrays
// greedy?

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MOVES[4][2] = {{0,1},{0,-1},{1,0},{-1,0}};
const int MN = 5004;
const int MOD = 1e9 + 7;

int arr[MN];
int taken[MN], untouchable[MN];
int n, k, bl, br;


int lcsa() {
    int b = -1e9-1, e = -1e9-1, l = 0, r = 0, gate = 0;
    bl = 0; br = 0;
    for(int i = 0; i < n; i++) {
        gate += taken[i];
        gaten += untouchable[i];
        // cout << "at i: " << i << " " << gate << endl;
        if(gate == 1 || gaten == 1) {
            continue;
        }
        if(taken[i] == -1) {
            l = i;
            r = i;
            e = -1e9-1;
        }

        if(e+arr[i] < arr[i]) {
            e = arr[i];
            l = i;
            r = i;
        }
        else {
            e += arr[i];
            r++;
        }

        if(e > b) {
            bl=l;
            br=r;
            b=e;
            // cout << "best " << bl << " to " << br << " is " << b << endl;
        }
    }
    return b;
}

int lcsan() {
    int b = 1e9+1, e = 1e9+1, l = 0, r = 0, gate = 0, gaten = 0;
    bl = 0; br = 0;
    for(int i = 0; i < n; i++) {
        gate += takeablen[i];
        gaten += untouchable[i];
        cout << "lcsan at i: " << i << " gate " << gate << " gaten " << gaten << endl;
        if(gate == 0 || gaten == 1) {
            continue;
        }
        if(taken[i] == 1) {
            l = i;
            r = i;
            e = 1e9+1;
        }

        if(e+arr[i] > arr[i]) {
            e = arr[i];
            l = i;
            r = i;
        }
        else {
            e += arr[i];
            r++;
        }

        if(e < b) {
            bl=l;
            br=r;
            b=e;
            // cout << "best " << bl << " to " << br << " is " << b << endl;
        }
    }
    return b*-1;
}

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    
    cin >> n >> k;
    for(int i = 0; i < n; i++) cin >> arr[i];
    int t = 0;
    for(int z = 0; z < k; z++) {
        int b = lcsa();
        int bn = lcsan();
        if(b > bn) {
            lcsa();
            t += b;
            cout << "from " << bl << " to " << br+1 << " is " << b << endl;
            taken[bl] += 1;
            taken[br+1] -= 1;
            if(bl==br) {
                untouchable[bl]+=1;
                untouchable[br+1]-=1;
            }
        }
        else {
            t += bn;
            cout << "bn from " << bl << " to " << br+1 << " is " << bn << endl;
            taken[bl] -= 1;
            taken[br+1] += 1;
            if(bl==br) {
                untouchable[bl]+=1;
                untouchable[br+1]-=1;
            }
        }
        for(int i = 0; i < n+1; i++) cout << taken[i]  << " ";
        cout << endl;
        for(int i = 0; i < n+1; i++) cout << untouchable[i]  << " ";
        cout << endl;
        for(int i = 0; i < n+1; i++) cout << takeablen[i]  << " ";
        cout << endl;
    }
    cout << t << endl;
    // for(int i = 0; i < n+1; i++) cout << taken[i]  << " ";
    // cout << endl;

    return 0;
}



// You need to just AC more

/*
11 11
23 -10 12 -2 -33 13 -5 55 23 -8 13
0   1  2   3  4  5   6 7  8   9 10


23 -10 12 -2 -33 13 -5 55 23 -8 13
0   0  0   0  0  1   0 0  0   0 0
*/



// // https://open.kattis.com/contests/zuzbvy/problems/maximumsubarrays
// // greedy?

// #include <bits/stdc++.h>
// #define ll long long
// // #define int long long
// #define endl "\n"
// #define pb(x) push_back(x)
// #define mp(x, y) make_pair(x, y)
// using namespace std;
// const int INF = 0x3f3f3f3f;
// const ll INFL = 0x3f3f3f3f3f3f3f3f;
// const int MOVES[4][2] = {{0,1},{0,-1},{1,0},{-1,0}};
// const int MN = 5004;
// const int MOD = 1e9 + 7;

// int arr[MN];
// int taken[MN], takeablen[MN], untouchable[MN];
// int n, k, bl, br;


// int lcsa() {
//     int b = -1e9-1, e = -1e9-1, l = 0, r = 0, gate = 0;
//     bl = 0; br = 0;
//     for(int i = 0; i < n; i++) {
//         gate += taken[i];
//         // cout << "at i: " << i << " " << gate << endl;
//         if(gate == 1) {
//             continue;
//         }
//         if(taken[i] == -1) {
//             l = i;
//             r = i;
//             e = -1e9-1;
//         }

//         if(e+arr[i] < arr[i]) {
//             e = arr[i];
//             l = i;
//             r = i;
//         }
//         else {
//             e += arr[i];
//             r++;
//         }

//         if(e > b) {
//             bl=l;
//             br=r;
//             b=e;
//             // cout << "best " << bl << " to " << br << " is " << b << endl;
//         }
//     }
//     return b;
// }

// int lcsan() {
//     int b = 1e9+1, e = 1e9+1, l = 0, r = 0, gate = 0, gaten = 0;
//     bl = 0; br = 0;
//     for(int i = 0; i < n; i++) {
//         if(i>0&&takeablen[i] == -1 && takeablen[i-1]==1) {
//             cout << "adding untouchable " << untouchable[i+1] << endl;
//             if(gaten != 1){
//                 untouchable[i] -= 1;
//                 untouchable[i-1] +=1;
//             }
//         }
//         gate += takeablen[i];
//         gaten += untouchable[i];
//         cout << "lcsan at i: " << i << " gate " << gate << " gaten " << gaten << endl;
//         if(gate == 0 || gaten == 1) {
//             continue;
//         }

//         if(takeablen[i] == 1 && takeablen[i+1]==-1) {
            
//             l = i;
//             r = i;
//             e = 1e9+1;
//             continue; 
//         }
//         if(taken[i] == 1) {
//             l = i;
//             r = i;
//             e = 1e9+1;
//         }

//         if(e+arr[i] > arr[i]) {
//             e = arr[i];
//             l = i;
//             r = i;
//         }
//         else {
//             e += arr[i];
//             r++;
//         }

//         if(e < b) {
//             bl=l;
//             br=r;
//             b=e;
//             // cout << "best " << bl << " to " << br << " is " << b << endl;
//         }
//     }
//     return b*-1;
// }

// int main() {
//     cin.sync_with_stdio(0); cin.tie(0);
    
//     cin >> n >> k;
//     for(int i = 0; i < n; i++) cin >> arr[i];
//     int t = 0;
//     for(int z = 0; z < k; z++) {
//         int b = lcsa();
//         int bn = lcsan();
//         if(b > bn) {
//             lcsa();
//             t += b;
//             cout << "from " << bl << " to " << br+1 << " is " << b << endl;
//             taken[bl] += 1;
//             takeablen[bl] += 1;
//             taken[br+1] -= 1;
//             takeablen[br+1] -= 1;
//             if(bl==br) {
//                 untouchable[bl]+=1;
//                 untouchable[br+1]-=1;
//             }
//         }
//         else {
//             t += bn;
//             cout << "bn from " << bl << " to " << br+1 << " is " << bn << endl;
//             takeablen[bl] -= 1;
//             takeablen[br+1] += 1;
//             untouchable[bl]+=1;
//             untouchable[br+1]-=1;
//         }
//         for(int i = 0; i < n+1; i++) cout << taken[i]  << " ";
//         cout << endl;
//         for(int i = 0; i < n+1; i++) cout << untouchable[i]  << " ";
//         cout << endl;
//         for(int i = 0; i < n+1; i++) cout << takeablen[i]  << " ";
//         cout << endl;
//     }
//     cout << t << endl;
//     // for(int i = 0; i < n+1; i++) cout << taken[i]  << " ";
//     // cout << endl;

//     return 0;
// }



// // You need to just AC more

// /*
// 11 11
// 23 -10 12 -2 -33 13 -5 55 23 -8 13
// 0   1  2   3  4  5   6 7  8   9 10


// 23 -10 12 -2 -33 13 -5 55 23 -8 13
// 0   0  0   0  0  1   0 0  0   0 0
// */