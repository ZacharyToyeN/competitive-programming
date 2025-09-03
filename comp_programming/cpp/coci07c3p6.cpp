// https://dmoj.ca/problem/coci07c3p6
// Diving back into segment trees (this one looks lazy)
// (segment trees) not so scary, but me not knowing basic logic is scarier

// shift function changed
// My file trying to find this bug is 245 lines long and has 46 output statements. . . I did not go insane this time unlike last time.
#include <bits/stdc++.h>

using namespace std;
const int MN = 1 << 18; // 2^18 = 262144

// 1-based indexing
// Since there are only 10 possible values, use a freq table ig
int segtree[MN * 2][11]; // segtree[i][j] is freq table of index i. i's children are i * 2, i * 2 + 1 and i's parent is i/2^1
int lazy[MN*2]; // the number of shifts that need to be made for the segment at index i

// gets the value of all the dial for a segment
int summed(int idx) {
    int tot = 0;
    for(int i = 0; i < 10; i++) tot += segtree[idx][i] * i;
    return tot;
}

int newArr[10];
// shifts all the dials over by amt (with wrap around)
void shift(int idx, int amt) {
    memset(newArr, 0, 10);
    if(amt == 0) return;
    amt %= 10;
    int last = segtree[idx][0];
    for(int i = 0; i < 10; i++) {
        newArr[(i+amt)%10] = segtree[idx][i];
    }
    for(int i = 0; i < 10; i++) {
        segtree[idx][i] = newArr[i];
    }
}


// push down
void pd(int i, int sl, int sr) {
    shift(i*2,  lazy[i]);
    shift(i*2+1,  lazy[i]);
    lazy[i*2] += lazy[i];
    lazy[i*2+1] += lazy[i];
    lazy[i] = 0;
}

void update(int l, int r, int sl, int sr, int idx) {
    if(sl >= l && sr <= r) { // fully contained
        lazy[idx]++;
        shift(idx, 1);
        return;
    }
    if(sl >= r || sr <= l) return; // not contained
    int mid = (sl + sr) / 2;
    pd(idx, sl, sr); // push down
    update(l, r, sl, mid, idx*2);
    update(l, r, mid, sr, idx*2+1);
    for(int i = 0; i < 10; i++) segtree[idx][i] = segtree[idx*2][i] + segtree[idx*2+1][i];
}


int query(int l, int r, int sl, int sr, int idx) {
    if(sl >= l && sr <= r) { // fully contained
        return summed(idx);
    }
    if(sl >= r || sr <= l) return 0; // fully outside the segment
    int mid = (sl + sr) / 2;
    pd(idx, sl, sr); // push down
    int a = query(l, r, sl, mid, idx*2) + query(l, r, mid, sr, idx*2+1);
    return a;
}


int main() {
    // N numbers and M queries
    int N, M;
    cin >> N >> M;
    for(int i = 0; i < N; i++) {
        char a;
        cin >> a;
        segtree[MN + i][(int)a - '0']++; // increase the freq array
    }

    // Build the segtree
    for(int i = MN - 1; i > 0; i--) {
        int l = i * 2, r = i * 2 + 1;
        for(int j = 0; j < 10; j++) segtree[i][j] = segtree[l][j] + segtree[r][j];
    }

    for(int i = 0; i < M; i++) {
        int a, b;
        cin >> a >> b;
        a--; // Because input indexes by 1 and the segtree indexes by 0
        cout << query(a, b, 0, MN, 1) << endl;
        update(a, b, 0, MN, 1);
    }

    return 0;
}
// You need to just AC more