// https://dmoj.ca/problem/bsfast

// more segtree. . ..  woooh
// Idea:
// use a max segtree and then binary search
// storing just minimum val, maybe index?

// return to being lazy and unreadable because I think I know what I'm doing
// bruh they encrypted the input :(

// if this works I feel like I know how normal segtrees work kinda

// wait frick I made it O(2N^2) because it just goes down the full array on query 0-MN
// just threw my idea out . . .
// query becomes binary search ?!?!?!?!?!?!

// less calling query?
// lets see
// if its fully outside dont call anymore
// if its inside call a max of logN times where N is the size of the contained piece
// if its partially contained then call a max of N times ????
// damn it
// only store val again because storing the

// not sure about time complexity right now but the complexity of partially contained call should be lowered . ..
// O(logN) I hope?

// ok worst case is still O(N^2) but perhaps it will work

    // if (segtree[idx*2] < k) return query(l, r, sl, mid, idx * 2, k);
    // else return query(l, r, mid, sr, idx * 2 + 1, k);

#include <bits/stdc++.h>
// #define ll long long
#define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
// const int INF =  0x3f3f3f3f;
const int INF = 0x3f3f3f3f3f3f3f;
const int MN = 1 << 20;

int segtree[MN * 2];

void update(int idx, int val) {
    idx += MN;
    segtree[idx] = val;
    while (idx > 1) { // How do I do the for loop version ? for (i = MN + idx; i >0; i>>1) {} doesn't work. . .
        idx /= 2;
        segtree[idx] = min(segtree[idx * 2], segtree[idx * 2 ^ 1]); // just takes the min
    }
}
// val, idx
pair<int, int> query(int l, int r, int sl, int sr, int idx, int k) {
    // cout <<"l " << l << " r " << r << " sl " << sl << " sr " << sr << " idx " << idx << " k " << k << endl;
    if (sl == sr-1 && (l <= sl && sr <= r)) { // necessary??
        if (segtree[idx] < k) return mp(segtree[idx], idx);
        else return {INF, INF};
    }
    if (l <= sl && sr <= r) { // needs change
        // need to find out which index it is
        if (segtree[idx*2] < k) {
            pair<int, int> potential = query(l, r, sl, (sl+sr)/2, idx*2, k);
            if (potential.first != INF) return potential;
        }
        pair<int, int> potentialR = query(l, r, (sl+sr)/2, sr, idx*2+1, k);
        if (potentialR.first != INF) return potentialR;
        return {INF, INF};
    }
    if (sr <= l || sl >= r) return {INF, INF}; // remains unchanged.

    // needs change
    int mid = (sl + sr) / 2;
    // int leftSide = query(l, r, sl, mid, idx * 2, k); // check if a val is in the left side
    // int rightSide = query(l, r, mid, sr, idx * 2 + 1, k);
    bool rightq = true;
    if (segtree[idx*2] < k) { // if there is a value on the left side then query then query
        pair<int, int>  potential = query(l, r, sl, mid, idx * 2, k);
        if (potential.first != INF) { // but if the value is out of range go to the right side of the range
            return potential;
        }
    }
    // else there must be a valid value on the right side
    pair<int, int>  potentialR = query(l, r, mid, sr, idx * 2 + 1, k); // then the K value on the right side
    if (potentialR.first != INF) return potentialR;
    return {INF, INF}; // THIS SHOULD NEVER HAPPEN



    // return min(leftSide, rightSide);
}

int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    for (int i = MN; i < MN * 2; i++) segtree[i] = INF;
    int N, Q;
    cin >> N >> Q;
    for (int i = MN; i < N + MN; i++) cin >> segtree[i];

    // build
    for (int i = MN - 1; i > 0; i--) {
        int l = i * 2;
        int r = i * 2 ^ 1;
        segtree[i] = min(segtree[l], segtree[r]); // just takes the min
    }
    int encryption = 0; // start no encryption
    for (int i = 0; i < Q; i++) { // gotta make it work somehow
        // now i just have to do "binary search on a int tree"
        int type, left, right, k; // must be less than k
        cin >> type;
        if (type == 1) {
            cin >> left >> right;
            left ^= encryption; right ^= encryption;
            update(left - 1, right); // classic 1 based indexing
        }
        else {
            if (encryption == INF) { // THIS SHOULD NEVER HAPPEN
                cout << "encryption was set to INF" << endl;
                encryption = 0;
            }

            cin >> left >> right >> k;
            left ^= encryption; right ^= encryption; k ^= encryption;

            // cout << "left " << (left) << "right " << (right) << " k " << (k) << endl;
            encryption = query(left-1, right, 0, MN, 1, k).second-MN+1;
            cout << encryption << endl;
            // cout << "encryption " << encryption << endl;
            // cout << "left " << (2^7) << endl;
        }
    }

    return 0;
}
// You need to just AC more (this is now free motivation)

/*
10 5
7 7 1 7 7 7 6 1 0 7
2 6 10 7
2 5 9 7
2 3 7 7
1 4 10
2 1 3 7



10 5
3 1 4 1 5 9 2 6 5 3
2 6 10 6
2 2 14 1
2 6 2 6
1 0 14
2 7 3 7

7
5
4
4 <- should be 7
*/