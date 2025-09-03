 // https://dmoj.ca/problem/ccc14s4

// Linesweep + Lazy segement tree
// Turns out theres no need for a lazy segement tree, taking advantage of the fact that you query the whole range

// forgot to do cordinate compression
// from segtree[i] to segtree[j] there are cordCompress[j] - cordCompress[i] panes
//
#include <bits/stdc++.h>
// #define ll long long
#define int long long
#define endl "\n"
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 2 << 19; // why not

int N, T; // T is min tint that I want.
// Should I be typing I or we always confuses me when writing comments. we dont like confusion, I guess I'm just talking to my self
int total; // total number of panes that are higher than the min
int segtree[MN * 2];
int overtree[MN * 2]; // # of panes over the minimum.
vector<int> cordCompress {0}; // cordinate compression
set<int> preCordCompress; // Make sure no dupes in cordinate compression because it's also the segtree indexes

struct update_struct {
    int y1;
    int y2;
    int x;
    int amount; // set negative for removal
};

// constructor function
struct update_struct makeUpdate(int x, int y1, int y2, int amount){
    struct update_struct new_update;
    new_update.x = x;
    new_update.y1 = y1;
    new_update.y2 = y2;
    new_update.amount = amount;
    return new_update;
};

// How the prio queue is sorted idk why it needs const& but ok
struct CompareXValues {
    bool operator()(update_struct const& update1, update_struct const& update2) {
        return update1.x > update2.x;
    }
};


// Updates in hopefully O(logN) but I'm not sure, probably worst case O(N) because then it would have to go all the way down
int massQueryUpdate(int sl, int sr, int index, int val, int minimumVal, int l, int r) {
    if (sr - sl <= 1) { // base case
        if (l <= sl && sr <= r) {
            segtree[index] += val;
            if (segtree[index] >= minimumVal) {
                overtree[index] = 1 * cordCompress[sr] - cordCompress[sl];
            }
            else overtree[index] = 0;
        }
        return overtree[index];
    }
    if (l >= sr || r <= sl) return overtree[index]; // fully not contained

    int mid = (sl + sr) / 2;
    int left = massQueryUpdate(sl, mid, index * 2, val, minimumVal, l, r);
    int right = massQueryUpdate(mid, sr, index * 2 + 1, val, minimumVal, l, r);
    overtree[index] = left + right;
    return left + right;
}

struct update_struct tempUpdate;

// At x1 from y1 y2 add t
// At x2 from y1 y2 subtract t
int32_t main () {
    cin.sync_with_stdio(0); cin.tie(0);
    int x1, x2, y1, y2, tint; // variables to get the input
    priority_queue<struct update_struct, vector<update_struct>, CompareXValues> updates; // not 100% what it sorts by
    cin >> N >> T;
    for (int i = 0; i < N; i++) {
        cin >> x1 >> y1 >> x2 >> y2 >> tint;
        tempUpdate = makeUpdate(x1, y1, y2, tint);
        updates.push(tempUpdate);
        tempUpdate = makeUpdate(x2, y1, y2, -1 * tint);
        updates.push(tempUpdate);
        preCordCompress.insert(y1);
        preCordCompress.insert(y2);

    }
    for (int i: preCordCompress) cordCompress.push_back(i);
    sort(cordCompress.begin(), cordCompress.end());
    int curStep = -1;
    while (!updates.empty()) {
        struct update_struct next_update = updates.top();
        updates.pop();
        y1 = next_update.y1; // Left
        y2 = next_update.y2; // Right
        tint = next_update.amount; // Amount to update by

        if(curStep == -1) curStep = next_update.x; // only query after all updates are done
        if (curStep != next_update.x) total += overtree[1]; // query only once per line
        curStep = next_update.x;

        auto right = lower_bound(cordCompress.begin(), cordCompress.end(), y2) - cordCompress.begin(); // up to the ith roomba
        auto left = lower_bound(cordCompress.begin(), cordCompress.end(), y1) - cordCompress.begin(); // up to the ith roomba

        massQueryUpdate(0, MN, 1, tint, T, left, right);

    }
    total += overtree[1];
    cout << total << endl;
    return 0;
}

/*
4
3
100 100 101 101 10000000
100 100 101 101 10000000
100 19 101 101 10000000
100 100 101 101 10000000

*/






















//  // https://dmoj.ca/problem/ccc14s4

// // Linesweep + Lazy segement tree
// // Turns out theres no need for a lazy segement tree, taking advantage of the fact that you query the whole range

// // forgot to do cordinate compression
// // from segtree[i] to segtree[j] there are cordCompress[j] - cordCompress[i] panes
// //
// #include <bits/stdc++.h>
// // #define ll long long
// #define int long long
// #define endl "\n"
// using namespace std;

// const int INF = 0x3f3f3f3f;
// const int MN = 2 << 11;

// int N, T; // T is min tint that I want.
// // Should I be typing I or we always confuses me when writing comments. we dont like confusion, I guess I'm just talking to my self
// int total; // total number of panes that are higher than the min
// int segtree[MN * 2];
// int overtree[MN * 2]; // # of panes over the minimum.
// vector<int> cordCompress {0};
// set<int> preCordCompress;
// struct update_struct {
//     int y1;
//     int y2;
//     int x;
//     int amount; // set negative for removal
// };
// // constructor function
// struct update_struct makeUpdate(int x, int y1, int y2, int amount){
//     struct update_struct new_update;
//     new_update.x = x;
//     new_update.y1 = y1;
//     new_update.y2 = y2;
//     new_update.amount = amount;
//     return new_update;
// };

// // How the prio queue is sorted
// struct CompareXValues {
//     bool operator()(update_struct const& update1, update_struct const& update2) {
//         return update1.x > update2.x;
//     }
// };


// // Updates in hopefully O(logN) but I'm not sure, probably worst case O(N) because then it would have to go all the way down
// int massQueryUpdate(int sl, int sr, int index, int val, int minimumVal, int l, int r) {
//     if (sr - sl <= 1) { // base case
//         if (l <= sl && sr <= r) {
//             segtree[index] += val;
//             // cout << sl << " " << sr << " seg " << segtree[index] << " and before " << segtree[index] - val << endl;

//             if (segtree[index] >= minimumVal) {
//                 // cout << "Overtree[" << index << "] is true segtree is " << segtree[index] << endl;
//                 overtree[index] = 1 * cordCompress[sr] - cordCompress[sl];
//                 cout << "Overtree[" << index << "] is " << overtree[index] << endl;

//             }
//             else overtree[index] = 0;
//             cout << sl << " " << sr << " Overtree " << overtree[index] << " " << cordCompress[sr] << " " << cordCompress[sl]<< endl;
//         }
//         // cout << "Overtree[" << index << "]: " << overtree[index] << endl;
//         return overtree[index];
//     }
//     if (l >= sr || r <= sl) return overtree[index]; // fully not contained

//     int mid = (sl + sr) / 2;
//     int left = massQueryUpdate(sl, mid, index * 2, val, minimumVal, l, r);
//     int right = massQueryUpdate(mid, sr, index * 2 + 1, val, minimumVal, l, r);
//     overtree[index] = left + right;
//     // if(left+right) cout << "Total" << left + right << endl;
//     return left + right;
// }

// struct update_struct tempUpdate;


// // At x1 from y1 y2 add t
// // At x2 from y1 y2 subtract t
// int32_t main () {
//     cin.sync_with_stdio(0); cin.tie(0);
//     int x1, x2, y1, y2, tint; // variables to get the input
//     priority_queue<struct update_struct, vector<update_struct>, CompareXValues> updates; // not 100% what it sorts by
//     cin >> N >> T;
//     for (int i = 0; i < N; i++) {
//         cin >> x1 >> y1 >> x2 >> y2 >> tint;
//         // cout << "Got in x1: " << x1 << " x2: " << x2 << " y1: " << y1 << " y2: " << y2 << " tint " << tint << endl;
//         tempUpdate = makeUpdate(x1, y1, y2, tint);
//         updates.push(tempUpdate);
//         tempUpdate = makeUpdate(x2 + 1, y1, y2, -1 * tint);
//         updates.push(tempUpdate);
//         preCordCompress.insert(y1);
//         preCordCompress.insert(y2);
//         // cordCompress.push_back(y1);
//         // cordCompress.push_back(y2);
//     }
//     for (int i: preCordCompress) cordCompress.push_back(i);
//     sort(cordCompress.begin(), cordCompress.end());
//     int curStep = -1;
//     while (!updates.empty()) {
//         cout << "CUR STEP IS " << curStep << endl;
//         struct update_struct next_update = updates.top();
//         updates.pop();
//         // x1 = next_update.x; // when the update happens
//         y1 = next_update.y1; // Left
//         y2 = next_update.y2; // Right
//         tint = next_update.amount; // Amount to update by
//         cout << "y1: " << y1 << " y2: " << y2 << " tint: " << tint << " x: " << next_update.x << endl;
//         if(curStep == -1) curStep = next_update.x; // only query after all updates are done
//         if (curStep != next_update.x) total += overtree[1]; // query only once per line
//         curStep = next_update.x;

//         auto right = lower_bound(cordCompress.begin(), cordCompress.end(), y2) - cordCompress.begin(); // up to the ith roomba
//         auto left = lower_bound(cordCompress.begin(), cordCompress.end(), y1) - cordCompress.begin(); // up to the ith roomba
//         // cout <<" Mass query update " << y1 << " " << y2 << " " << tint << " Qu # " << next_update.x << endl;
//         // cout << "Left: " << left << " Right: " << right << endl;
//         massQueryUpdate(0, MN, 1, tint, T, left, right);

//         cout << total << endl;
//     }
//     total += overtree[1];

//     cout << total << endl;

//     for(auto i: cordCompress) cout << "cordCompress " << i << " ";
//     cout << endl;
//     return 0;
// }

// /*
// 4
// 3
// 100 100 101 101 10000000
// 100 100 101 101 10000000
// 100 19 101 101 10000000
// 100 100 101 101 10000000

// */