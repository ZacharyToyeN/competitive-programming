// https://dmoj.ca/problem/ds3
// Becoming google translate
// time: 35 min
// debug: 3 hours because I can't read
#include <bits/stdc++.h>
using namespace std;
const int INF = 0x3f3f3f3f;

void update(int, int, int[], int[], int[]);
int min_qry(int, int, int, int, int, int[], int[], int[]);
int gcf_qry(int, int, int, int, int, int[], int[], int[]);
int gcf_cnt_qry(int, int, int, int, int, int, int[], int[], int[]);

int main () {
    int arr_len, operations, scan_ele, newlineEater;
    scanf("%d %d", &arr_len, &operations);
    // scanf("%d", &newlineEater);
    const int TSZ = ceil(log2(arr_len));
    int new_len = pow(2, TSZ);

    int smin[new_len*2] = {}, sgcf[new_len*2] = {}, gcf_cnt[new_len*2] = {};
    for (int i = 0; i < new_len; i++) {
        smin[i] = INF;
        sgcf[i] = 1;
        gcf_cnt[i] = 0;
    }
    for (int i = new_len; i < arr_len + new_len; i++) {
        scanf("%d", &scan_ele);
        smin[i] = scan_ele;
        sgcf[i] = scan_ele;
        gcf_cnt[i] = 1;
    }
    // scanf("%d", &newlineEater);
    for (int i = new_len + arr_len; i < new_len - arr_len; i ++) {
        smin[i] = INF;
        sgcf[i] = -1;
        gcf_cnt[i] = 0;
    }

    // build iterative
    for (int i = new_len-1; i > 0; i--) {
        smin[i] = min(smin[i*2],smin[i*2+1]);
        sgcf[i] = gcd(sgcf[i*2],sgcf[i*2+1]);
        if (sgcf[i] == sgcf[i*2]) gcf_cnt[i] += gcf_cnt[i*2];
        if (sgcf[i] == sgcf[i*2+1]) gcf_cnt[i] += gcf_cnt[i*2+1];
    }

    for (int i = 0; i < operations; i++){
        for (int j = 0; j < new_len * 2; j ++ ) cout << gcf_cnt[j] <<" ";
        cout << endl;

        scanf("%d", &newlineEater); // why do I need this
        char q;
        int l, r, gcf;
        scanf("%c %d %d", &q, &l, &r);

        if (q == 'C') update(l-1+new_len, r, smin, sgcf, gcf_cnt);
        if (q == 'M') printf("%d\n", min_qry(1, 0, new_len, l-1, r, smin, sgcf, gcf_cnt));
        if (q == 'G') printf("%d\n", gcf_qry(1, 0, new_len, l-1, r, smin, sgcf, gcf_cnt));
        if (q == 'Q') {
            gcf = gcf_qry(1, 0, new_len, l-1, r, smin, sgcf, gcf_cnt);
            printf( "%d\n", gcf_cnt_qry(1, 0, new_len, l-1, r, gcf, smin, sgcf, gcf_cnt));
        }
    }
    return 0;
}

void update(int i, int v, int smin[], int sgcf[], int gcf_cnt[]){
    smin[i] = v;
    sgcf[i] = v;
    while(i > 1){
        smin[i/2] = min(smin[i],smin[i ^ 1]); // my beloved XOR
        sgcf[i/2] = gcd(sgcf[i],sgcf[i ^ 1]);
        gcf_cnt[i/2] = 0;
        cout << i << " failing at " << sgcf[i/2] << " compared " << sgcf[i/2] << ", " << sgcf[i/2^1] << endl;
        if (sgcf[i/2] == sgcf[i]) gcf_cnt[i/2] += gcf_cnt[i];
        if (sgcf[i/2] == sgcf[i^1]) gcf_cnt[i/2] += gcf_cnt[i^1];
        cout << "now " << gcf_cnt[i/2] << endl;
        i /= 2;
    }
    cout << "new" << endl;
    for (int j = 0; j < 8; j ++ ) cout << gcf_cnt[j] <<" ";
    cout << endl;
}

int min_qry(int i, int sl, int sr, int l, int r, int smin[], int sgcf[], int gcf_cnt[]) {
    if (l <= sl && sr <= r) return smin[i];
    if (r <= sl || sr <= l) return INF;
    int mid = (sl + sr) / 2;
    return min (min_qry(i*2, sl, mid, l, r, smin, sgcf, gcf_cnt), min_qry(i * 2 + 1, mid, sr, l, r, smin, sgcf, gcf_cnt));
}

int gcf_qry(int i, int sl, int sr, int l, int r, int smin[], int sgcf[], int gcf_cnt[]) {
    if (l <= sl && sr <= r) return sgcf[i];
    if (r <= sl || sr <= l) return -1;
    int mid = (sl + sr) / 2;
    int rl = gcf_qry(i*2, sl, mid, l, r, smin, sgcf, gcf_cnt); // returned left
    int rr = gcf_qry(i*2+1, mid, sr, l, r, smin, sgcf, gcf_cnt); // returned right
    if (rl == -1) return rr;
    if (rr == -1) return rl;
    if (rl == -1 && rr == -1) return 1;
    return gcd(rl, rr);
}

int gcf_cnt_qry(int i, int sl, int sr, int l, int r, int v, int smin[], int sgcf[], int gcf_cnt[]) {
    // cout << "index " << i << " | sl " << sl << " | sr " << sr << "  | l " << l << " | r " << r << endl;
    if (l <= sl && sr <= r) {
        if (sgcf[i] == v) return gcf_cnt[i];
        return 0;
    }
    if (r <= sl || sr <= l) return -1;
    int mid = (sl + sr) / 2;
    int rl = gcf_cnt_qry(i*2, sl, mid, l, r, v, smin, sgcf, gcf_cnt); // returned left
    int rr = gcf_cnt_qry(i * 2 + 1, mid, sr, l, r, v, smin, sgcf, gcf_cnt); // returned right
    if (rl == -1) return rr;
    if (rr == -1) return rl;
    if (rl == -1 && rr == -1) return 1;
    return rl + rr;
}