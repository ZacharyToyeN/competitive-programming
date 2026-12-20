// https://dmoj.ca/problem/dmopc15c1p6
// I give up on https://dmoj.ca/problem/lazy and I've bothered balint enough this week.
// Why put https://dmoj.ca/problem/lazy first on the slides it's way harder. . . I mean I probably should read all questions before attempting like in a contest but where's my linear progression?

// dual operations
// single type updates |====| Range update addition
// wtf is that sum query? Math past grade 11, my weakness
// maybe something with https://cp-algorithms.com/algebra/binary-exp.html#implementation
// Looks like I'm looking at the editorial for this query
// "Fermat's Little Theorem and binomial expansion via Pascal's Triangle" - editiorial
// damn it's grade 11 math :( guess I suck
// Wow making M always prime makes the question easier

// you can do it! :)
#include <bits/stdc++.h>
#define FR(i, n) for(int i = 0; i < (n); i++)
#define dbgArr(arr, n) {cerr << #arr; FR(_i, n) cerr << ' ' << (arr)[_i]; cerr << endl;} // nice macro you got there
#define int long long // needed because x = 1e5
using namespace std;
const int INF = 0x3f3f3f3f;
const int MN = 262144; // 2^18 I spent a day forgetting about this
int segtree[MN * 2], lazy[MN * 2];


// I spelled it right, that means I don't fail this time
void propagate(int idx, int segl, int segr) {
    int mid = (segl + segr) / 2;
    segtree[idx * 2] += lazy[idx] * (mid - segl);
    segtree[idx * 2 + 1] += lazy[idx] * (segr - mid);
    lazy[idx * 2] += lazy[idx];
    lazy[idx * 2 + 1] += lazy[idx];
    lazy[idx] = 0;
};

// Being lazy
int rangeUpdate(int idx, int segl, int segr, int left, int right, int val) {
    if (right <= segl || segr <= left) return segtree[idx]; // I forgot about this and was debugging for like 1 hour
    if (left <= segl && segr <= right) {
        lazy[idx] += val;
        segtree[idx] += (segr - segl) * val;
        return segtree[idx];
    }
    propagate(idx, segl, segr);
    int mid = (segl + segr) / 2;
    int retL = rangeUpdate(idx * 2, segl, mid, left, right, val);
    int retR = rangeUpdate(idx * 2 + 1, mid, segr, left, right, val);
    segtree[idx] = retL + retR; // OPERATION
    return segtree[idx];
};

// I can't find the geometric series here or whatever pattern it is.
// IT WAS A GEOMETRIC SERIES or atleast pascal's triangle is a geometric series, which is half.
int query(int idx, int segl, int segr, int left, int right) {
    if (right <= segl || segr <= left) {
        return 0;
    }
    if (left <= segl && segr <= right) {
        return segtree[idx];
    }
    propagate(idx, segl, segr);
    int mid = (segl + segr) / 2;
    int retL = query(idx * 2, segl, mid, left, right);
    int retR = query(idx * 2 + 1, mid, segr, left, right);
    return retL + retR; // OPERATION
};


int32_t main () {
    cin.sync_with_stdio(0); cin.tie(0);
    int M, N, Q, num;
    int qType, l, r, x;
    cin >> M >> N >> Q;

    for (int i = 0; i < N; i++) {
        cin >> num;
        segtree[MN + i] = num;
    }
    // INPUT DONE

    for (int i = MN - 1; i > 0; i--) { // build
        segtree[i] = segtree[i * 2] + segtree[i * 2 + 1]; // OPERATION
    }
    // dbgArr(segtree, 1);

    for (int i = 0; i < Q; i++) {
        cin >> qType;
        if (qType == 1) {
            cin >> l >> r >> x;
            rangeUpdate(1, 0, MN, l - 1, r, x);
        }
        else { // qType == 2
            cin >> l >> r;
            cout << query(1, 0, MN, l - 1, r) % M << "\n";
        }
    }
    return 0;
}

/*
generating cases to see where negatives are coming from
254632 10 20
1 2 3 4 5 6 7 8 9 10
2 1 10
2 3 7
1 3 7 345215
2 3 7
1 1 9 213532461
1 4 8 113533
1 2 10 342563571
2 3 4
2 7 10
1 3 9 178
1 2 10 3561
2 3 5
2 1 7
2 4 8
1 6 8 11213
2 1 10
1 1 10 1234
1 4 9 1234
2 2 8
2 3 10

expected out:
55
25
198308
254194
85814
194644
194744
83546
141369
189369
24492

*/