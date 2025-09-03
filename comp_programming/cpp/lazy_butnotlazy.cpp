// https://dmoj.ca/problem/lazy

// not being lazy

#include <bits/stdc++.h>
using namespace std;
#define int long long
// NOTE mn is kinda not the maximum number it's the max size of the array, and half the max of the segtree
int mn = 131072; // set to a 2^n later
const int INF = 0x3f3f3f3f; // Balint said something about making a inf using a hex number, this one I think
 
// pre define funcs
int range_update (int, int, int, int, int, int, int, int, int[], int[], int[]); // intttttttttttttttttttttts
int query(int, int, int, int, int, int, int[], int[], int[]);

int32_t main() {
    // fill_n(segtree, mn, INF); // initalize to all INFs |vectors only
    int N, Q, temp_builder, qtype; // Declearing stuff for stuff, wow I'm so good at documentation this is so descriptive
    int l, r, v; // This is for the queries
    scanf("%lld %lld", &N, &Q);
    mn = pow(2, ceil(log2(N))); // Change the mn ?
    int segtree[mn * 2]; // Back half is my og array
    int lazy[mn * 2] = {}; // Lazy value of the tree, segtree[i] has a lazy value of lazy[i]
    int lazy_type[mn * 2] = {}; // what type it is, type 1 should be addition, type 2 should be setting the value

    for (int i = 0; i < mn*2; i++) { // pls work, oh its size is mn * 2, must be exact
        segtree[i] = INF;
    }
    for (int i = 0; i < N; i++){ // scan in to the back half of the tree
        scanf("%lld", &temp_builder);
        segtree[mn + i] = temp_builder;
    }

    for (int i = mn - 1; i > 0; i--) { // build tree no recursion
        segtree[i] = min(segtree[i * 2], segtree[i * 2 + 1]);
    }


    // INPUT should be fine, yes you have checked.
    for (int i = 0; i < Q; i++) { // just going through

        scanf("%lld", &qtype);
        if (qtype == 1){ // add
            scanf("%lld %lld %lld", &l, &r, &v);
            range_update(1, 0, mn, l-1, r, v, 1, mn, segtree, lazy, lazy_type); // r+1 because it's suppose to be inclusive but it's not.
        }
        else if (qtype == 2) { // set val
            scanf("%lld %lld %lld", &l, &r, &v);
            range_update(1, 0, mn, l-1, r, v, 2, mn, segtree, lazy, lazy_type); // r+1 because it's suppose to be inclusive but it's not.
        }
        else { // qtype == 3
            scanf("%lld %lld", &l, &r);
            printf("hi %lld\n", query(1, 0, mn, l-1, r, mn, segtree, lazy, lazy_type));
        }
    }
    return 0;
}


// index is where i am in the tree
// segment_start - segmenet_end is the indices of the segment if they were on the array
// left - right is the left and right of the update
// value is the value that I'm increasing each element between l - r
// Looks kinda like a query from segtree.py
int range_update (int index, int segment_start, int segment_end, int left, int right, int value, int lazy_type1, int mn, int segtree[], int lazy[], int lazy_type[]) {
    if ((left <= segment_start) && (segment_end <= right)){ // segment is fully contained
        return segtree[index]
    }
    // This one has to come AFTER because = and =, makes it go back and forth between 2 values
    if ((left >= segment_end) || (right <= segment_start)) { // segment is fully not contained (or is just len 1) nvm
        return segtree[index];
    }
    // The main case
    // segment is partially contained
    int mid = (segment_start + segment_end) / 2;
    int returned_left = range_update(index * 2, segment_start, mid, left, right, value, lazy_type1, mn, segtree, lazy, lazy_type); // left recursion
    int returned_right = range_update(index * 2 + 1, mid, segment_end, left, right, value, lazy_type1, mn, segtree, lazy, lazy_type); // right recusion
    segtree[index] = min(returned_left, returned_right); // It's a min segtree
    return segtree[index]; // dont need it but it must be a int function for the other returns
}


// a little bit of copy and paste and code translation from segtree.py
// returns the min of range [l - r)
int query(int index, int segment_start, int segment_end, int left, int right, int mn, int segtree[], int lazy[], int lazy_type[]) {
    if (left <= segment_start && segment_end <= right) {
        return segtree[index]; // fully contained
    }
    if (right <= segment_start || left >= segment_end) {
        return INF;
    }
    int mid = (segment_start + segment_end) / 2; // int div
    propgate(index, segment_start, segment_end, mn, segtree, lazy, lazy_type);

    int returned_left = query(index * 2, segment_start, mid, left, right, mn, segtree, lazy, lazy_type); // left recursion
    int returned_right = query(index * 2 + 1, mid, segment_end, left, right, mn, segtree, lazy, lazy_type); // right recusion
    return min(returned_left, returned_right);
}



/*
5 3
1 2 3 4 5
3 2 4
2 2 4 10
3 2 5

*/

/*
Time for my own unit tests :)


5 5
1 2 3 4 5
3 2 5
1 2 3 100
3 2 2
2 1 2 111
3 2 4


out should be:
2
102
4
*/