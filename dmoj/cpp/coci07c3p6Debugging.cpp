// https://dmoj.ca/problem/coci07c3p6
// Diving back into segment trees (this one looks lazy)
// not so scary, nvm its scary

// problem with lazy tree not working? pd? maybe something else? ahhh
#include <bits/stdc++.h>

using namespace std;
const int MN = 1 << 18; // 2^18 = 262144

// 1-based indexing
// Since there are only 10 possible values, use a freq table ig
int segtree[MN * 2][11]; // segtree[i][j] is freq table of index i. i's children are i * 2, i * 2 + 1 and i's parent is i/2^1
int lazy[MN*2]; // the number of shifts that need to be made for the segment at index i

// the sum of the dials at a segment
int summed(int idx) {
    int tot = 0;
    for(int i = 0; i < 10; i++) tot += segtree[idx][i] * i;
    return tot;
}

// shifts over all the dials at a segment by amt
void shift(int idx, int amt) {
    if(idx == 262145) cout << "shift attempt " << idx << " " << amt <<endl;
    // if(idx == MN + 2 || idx == 131073) cout << "shift-1 " << idx << " " << amt <<endl;
    if(amt == 0) return;
    if(idx == 262145) {
        cout << idx <<" test ";
        for(int i = 0; i < 10; i++) {
            cout << segtree[idx][i] << " ";
        }
    } cout << endl;
    // if(idx == MN + 2 || idx == 131073) cout << "shift " << idx << " " << amt <<endl;
    amt %= 10;
    int last = segtree[idx][0];
    int position = 0;
    for(int i = 0; i < 10; i++) {
        if(idx == 262145) cout << "Assigning " << (position+amt)%10 << " to " << position << endl;
        segtree[idx][position] = segtree[idx][(position+amt)%10];
        position = (position+amt)%10;
        // This code was very bad, also I can't read
        // int temp = segtree[idx][(i+amt)%10];
        // segtree[idx][(i+amt)%10] = last;
        // last = temp;
    }
    segtree[idx][amt] = last;
    if(idx == 262145) {
        cout << idx <<" test ";
        for(int i = 0; i < 10; i++) {
            cout << segtree[idx][i] << " ";
        }
    }cout << endl;
    // cout << "Shifting idx "<< idx << " by " << amt << " sum is now " << summed(idx) << endl;

}

// push down
void pd(int i, int sl, int sr) {
    // cout << i << ": " << sl << ", " << sr << " val: " << lazy[i]  << " pushing down/shifting " << i*2 <<  " "<<i*2 + 1 << endl;
    if(i == 131072) cout << lazy[i] << endl;
    shift(i*2, lazy[i]);
    shift(i*2+1, lazy[i]);
    lazy[i*2] += lazy[i];
    lazy[i*2+1] += lazy[i];
    lazy[i] = 0;
    // cout << "At " << i << " lazy is " << lazy[i] << endl;
}

void update(int l, int r, int sl, int sr, int idx) {
    if(sl >= l && sr <= r) {
        // cout << "Update affect  ";
        // cout << "Idx: " << idx << " l: " << l << " r: " << r << " sl: " << sl << " sr: " << sr << endl;
        lazy[idx]++;
        shift(idx, 1);

        // cout << "Numbers after update: ";
        // for(int i = 0; i < 10; i++) {
        //     cout << segtree[idx][i] << " ";
        // }
        // cout << endl;

        return;
    }
    if(sl >= r || sr <= l) return;
    int mid = (sl + sr) / 2;
    pd(idx, sl, sr);
    update(l, r, sl, mid, idx*2);
    update(l, r, mid, sr, idx*2+1);
    for(int i = 0; i < 10; i++) segtree[idx][i] = segtree[idx*2][i] + segtree[idx*2+1][i];

}


int query(int l, int r, int sl, int sr, int idx) {
    // cout << "Idx: " << idx << " l: " << l << " r: " << r << " sl: " << sl << " sr: " << sr << endl;
    if(sl >= l && sr <= r) {
        cout << idx << " Returned " << summed(idx) << endl;
        return summed(idx);
    }
    if(sl >= r || sr <= l) return 0;
    int mid = (sl + sr) / 2;
    pd(idx, sl, sr);
    int a = query(l, r, sl, mid, idx*2) + query(l, r, mid, sr, idx*2+1);
    cout << "Index " << idx << " returning " << a << endl;
    return a;
}


// O(N) time testing
int dials[MN]; // the value of the ith dial
int queryN(int l, int r) {
    int tot = 0;
    for(int i = l; i < r; i++) tot+= dials[i];
    return tot;
}
void updateN(int l, int r) {
    for(int i = l; i < r; i++) dials[i] = (dials[i]+1)%10;
}

int start[MN];
pair<int, int> queries[MN];

int main() {
    // N numbers and M queries
    // int N, M;
    // cin >> N >> M;
    int N = rand() % 100 + 1;
    int M = rand() % 100 + 1;
    N = 10;
    M = 10;
    for(int i = 0; i < N; i++) {
        // char a;
        // cin >> a;
        // segtree[MN + i][(int)a - '0']++;
        int a = rand() % 10;
        segtree[MN + i][a]++;
        dials[i] = a;
        start[i] = a;
    }

    // Build the segtree
    for(int i = MN - 1; i > 0; i--) {
        int l = i * 2, r = i * 2 + 1;
        for(int j = 0; j < 10; j++) segtree[i][j] = segtree[l][j] + segtree[r][j];
    }

    for(int i = 0; i < M; i++) {
        // int a, b;
        // cin >> a >> b;
        int a = rand() % N + 1;
        int b = rand() % N + 1;
        queries[i] = {a, b};
        a--;
        // cout << "q " << a << " " << b << endl;
        int ans = query(a, b, 0, MN, 1);
        cout << ans << endl;
        update(a, b, 0, MN, 1);
        if(ans != queryN(a, b)) {
            cout << "ERRRROR!!!" << endl;
            cout << "N: " << N << " M: " << M << endl;
            for(int j = 0; j< N; j++) cout << start[j] << " ";
            cout << endl;
            for(int j = 0; j < i; j++) cout << queries[j].first << " " << queries[j].second << endl;
            cout << "error at last query O(N): " << queryN(a, b) << " O(logN): " << ans << endl;
        }
        updateN(a, b);
        cout << "dials at " << i << ": ";
        for(int j = 0; j < N; j++) cout << dials[j] << " ";
        cout << endl;
        cout << "Numbers ";
        for(int i = 0; i < 10; i++) {
            cout << segtree[1][i] << " ";
        }
        cout << endl;

        // cout << "\n\nchecking lazy "<< endl;
        // for(int i = 0; i < MN*2; i++) {
        //     if(lazy[i] != 0) {
        //         cout << "lazy[" << i << "] is " << lazy[i]<< endl;
        //     }
        // }
        // cout << "Lazy 32768:" << lazy[32768] << endl;
        cout << "Lazy 262145: " << lazy[262145] << endl;
        cout << "Val 262145: " << summed(262145) << endl;
        cout << "Lazy of 131072:" << lazy[131072] << endl;
        // cout << endl;
    }
    // cout << "all queries " << endl;
    // for(int j = 0; j < M; j++) cout << "query " << j << ": " <<queries[j].first << " " << queries[j].second << endl;


    // for(int i = MN; i < MN*2; i++) {
    //     for(int j = 0; j < 10; j++) {
    //         if(segtree[i][j] != 0) {
    //             cout << "segtree[" << i << "] is dialed at " << j << " Times: " << segtree[i][j] << endl;
    //         }
    //     }
    // }

    return 0;
}
// You need to just AC more
/*


10 10
7 5 3 5 6 2 9 1 2 7
1 10
4 7
1 7
3 7
2 9
8 10
3 4
1 3
6 8
3 10

7 5 3 5 6 2 9 1 2 7 STARTING
8 6 4 6 7 3 0 2 3 8 AFTER 1
8 6 4 7 8 4 1 2 3 8 AFTER 2
9 7 5 8 9 5 2 2 3 8 AFTER 3
============================
9 7 6 9 0 6 3 2 3 8 AFTER 4
============================
9 8 7 0 1 7 4 3 4 8 AFTER 5

Expected
47
16
38
29
36


// index 262145 is 1 less for some reason somewhere
// 262145


// NOT TRUE!
// checking query 5
// 2,4 has been shifted an extra time (index 131073)
// wonder why?
*/