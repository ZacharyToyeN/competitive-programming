// https://dmoj.ca/problem/dmpg17g2

// Negative values are bad and shouldn't be included unless between 2 positive values that have a sum greater than or equal to it
// Idea:

// Storing: Max value, maximum prefix, and maximum suffix, and total sum

// Run a prefix sum and a suffix sum so that the max value of a parent can be max left, max right, suffix left + prefix right
// at segments of size 1 it's just the value of the array

// long long is twice the calcuations ?

// time complexity QlogN? because updates and queries are both in logN because segment tree

// are there are more cases for maxVal ?
// . . . expanding inf

#include <bits/stdc++.h>
// #define ll long long
#define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF =     0x3f3f3f3f3f3f3f;
// const int INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 1 << 17; // 2 ^ 17

int N, Q; // size N, with Q queries

struct segment {
    int maxVal; // max value possible as a contiguous subsequence within the interval
    int prefix; // max prefix possible
    int suffix; // max suffix possible
    int sum; // the sum of the whole sub array
};
struct segment segtree[MN * 2];
struct segment merge(struct segment leftSide, struct segment rightSide) {
    struct segment temp;
    // 1 2 3 4 5 6 7 8
    // ------- -------
    // Merge L, R
    // the sum is L sum + R sum

    // prefix is the prefix of L, or the prefix of R + TOTAL L (DOES THIS WORK) ??
    // the suffix is the suffix of R or, suffix L + total R ??????
    // because 1 merge to 2, total 1 + prefix 2 = 3
    // 1 - 2 merge to 3 - 4, total 1-2 + prefix 3-4 = 10
    // 1 - 4 merge to 5 - 8, total 1-4 + prefix 5-8 = 22
    // If a value isn't part of prefix of i {1, -2, 3, -5, 3, 1, -3, 2} + {5, 6, -10, 2, 5, -2, 3, 9}
    //                                       |------|   Not part of prefix
    // then there is no point in checking any prefix that doesn't include the R side, and if using the right side, considering the whole interval
    // is useless because I already have sum, and it must remain a prefix so using the prefix of R is the right idea.
    // Since it must remain a prefix then total L must be added.

    // I think that the same logic should work with suffix.

    // the best is what I had before, maxVal L, maxVal R, maxVal of combined,
    // because values outside of maxVal L, R or combine have already be deemed unusable

    // Keeping the max prefix and suffix is all just for this (or so I think)
    // maxVal of combined should be suffix L + prefix R (since the suffix ends where the prefix starts, that means that it can catch all mid cases).
    temp.sum = leftSide.sum + rightSide.sum;
    temp.prefix = max(leftSide.prefix, rightSide.prefix + leftSide.sum); // the max prefix is the last prefix
    temp.suffix = max(rightSide.suffix, leftSide.suffix + rightSide.sum);
    temp.maxVal = max(leftSide.maxVal, rightSide.maxVal);
    temp.maxVal = max(leftSide.suffix + rightSide.prefix, temp.maxVal);
    // there are more cases ???
    temp.maxVal = max(leftSide.sum + rightSide.sum, temp.maxVal); // probably not but eh

    return temp;
}

// lets see if I remember
void update(int val, int idx) {
    idx = idx + MN;
    segtree[idx] = {val, val, val, val}; // just the normal array
    while (idx > 1) {
        idx /= 2;
        segtree[idx] = merge(segtree[idx * 2], segtree[idx * 2 ^ 1]);
    }
}

// query must be different aswell, similar to update
// return value only because I already have the range due to being recusive (segl, segr)
// don't need to worry about case with having juts 1 element because of left OR right OR combined takes care of it if you think about it.
struct segment query(int l, int r, int segl, int segr, int idx) {
    struct segment outside = {-INF, -INF, -INF, -INF}; // wow that's cool
    if (l <= segl && r >= segr) return segtree[idx];
    if (segr <= l || r <= segl) return outside;

    // else it's partially inside
    int mid = (segl + segr) / 2;
    struct segment leftSide = query(l, r, segl, mid, idx * 2);
    struct segment rightSide = query(l, r, mid, segr, idx * 2 + 1);

    struct segment parent = rightSide;
    if (leftSide.maxVal > rightSide.maxVal) parent = leftSide;
    if (leftSide.maxVal == -INF || rightSide.maxVal == -INF ) return parent; // no other option

    parent = merge(leftSide, rightSide);
    return parent;
}

int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    for (int i = MN; i < MN * 2; i++) { // all -inf
        segtree[i] = {-INF, -INF, -INF, -INF};
    }

    cin >> N >> Q;
    for (int i = 0; i < N; i++) {
        int temp;
        cin >> temp;
        segtree[MN + i] = {temp, temp, temp, temp};
    }

    // // merge for the win!
    for (int idx = MN - 1; idx > 0; idx--) segtree[idx] = merge(segtree[idx * 2], segtree[idx * 2 ^ 1]);

    for (int i = 0; i < Q; i++) {
        char type;
        int l, r;
        cin >> type >> l >> r;
        if (type == 'S') {
            update(r, l - 1); // it's swap ith sword for value x, imagine having swords with negative power.
        }
        else if (type == 'Q') {
            int outputting;
            outputting = query(l - 1, r, 0, MN, 1).maxVal; // idx is +1 but it's normal l, r+1
            cout << outputting << endl;
        }
    }

    return 0;
}
// You need to just AC more (this is now free motivation)

/*
10 10
878 461 -314 363 741 -97 601 -79 901 -162
S 6 605
Q 2 9
S 4 -954
Q 1 4
S 7 -245
S 3 185
Q 4 4
Q 7 10
S 5 818
Q 2 5


RETURNS:
0 878 461 -314 363 741 605 601 -79 901 -162
should be 3279 for the whole range
0 878 461 -314 -954 741 -97 601 -79 901 -162
1339
0 878 461 185 -954 741 -97 -245 -79 901 -162
-954
0 878 461 185 -954 741 -97 -245 -79 901 -162
901
0 878 461 185 -954 818 -97 -245 -79 901 -162
should be 818



20 6
-831 -493 -914 163 47 -282 -417 -899 311 105 574 509 339 482 755 558 523 -421 311 -657
Q 3 5
Q 10 10
Q 4 20
Q 1 20
Q 2 3
Q 1 4

Returns
210
105
4156
4156
-914 WRONG should be
163

*/
/*

20 3
-831 -997 -9999 163 47 -282 -417 -899 311 105 574 509 339 482 755 558 523 -421 311 -657
Q 2 3
Q 2 2
Q 13 13



8 6
99999 -282 -417 -1 -432 -2345 2 300000
Q 1 8
Q 3 5
Q 3 3
S 3 -32593446
Q 1 6
Q 8 4

*/
