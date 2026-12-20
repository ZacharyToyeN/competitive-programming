// https://dmoj.ca/problem/lazy

// doing this from the ground up because What the hell was I doing?
// look like indexing starts at 1, and it's a template minimum segtree
// AHHHHHHHHHH now I remember
// I was going insane because of the add, replace

// trying lazy from memory first, yea I forgot parts. . .

#include <bits/stdc++.h>
#define ll long long
#define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
// const int INF = 0x3f3f3f3f;
const ll INF = 0x3f3f3f3f3f3f3f3f;
const int MN = 1 << 17;
// lazyType = 0 for add, 1 for override
int lazy[MN * 2], segtree[MN * 2], lazyType[MN * 2];


void pushDown(int idx) {
    int l = idx * 2, r = idx * 2 + 1;
    if (lazyType[idx] == 0) {
        segtree[l] += lazy[idx]; // dont multipled by the number of elements it represents
        segtree[r] += lazy[idx]; // I forgot about this, well I dont need it
        lazy[l] += lazy[idx]; // forgor this
        lazy[r] += lazy[idx];
    }
    else {
        segtree[l] = lazy[idx];
        segtree[r] = lazy[idx];
        lazy[l] = lazy[idx];
        lazy[r] = lazy[idx];
        lazyType[l] = lazyType[idx]; // and this
        lazyType[r] = lazyType[idx];
    }
    lazy[idx] = 0;
    lazyType[idx] = 0;
}

// can this even be iterative? I guess starting from the top?
// recursive I guess
int addUpdate(int l, int r, int sl, int sr, int idx, int val) {
    if (l <= sl && r >= sr) {
        lazy[idx] += val; // just add incase there is already an override
        // don't reset the type, because if it's already an override keep it that way, else it's already a add type
        segtree[idx] += val ; // NOT multipled by # of elements it represents in the array
        cout << "Full containment " << idx << " val: " << segtree[idx] << endl;
        cout <<" min val " << segtree[idx] << " l: " << l << " r: " << r << " sl: " << sl << " sr: " << sr << " idx: " << idx << " val: " << val << endl;
        return segtree[idx];
    }
    if (r <= sl || l >= sr) { // not in update range
        return segtree[idx]; // MUST return segtree[idx] NOT inf for updates
    }
    pushDown(idx); // do this before anything otherwise nothing will be updated. . .
    int mid = (sl + sr) / 2;
    int lr = addUpdate(l, r, sl, mid, idx * 2, val);
    int rr = addUpdate(l, r, mid, sr, idx * 2 + 1, val);
    segtree[idx] = min(lr, rr);
    cout << "left return " << lr << " right return " << rr << endl;
    cout << "min val " << segtree[idx] << " l: " << l << " r: " << r << " sl: " << sl << " sr: " << sr << " idx: " << idx << " val: " << val << endl;
    return segtree[idx];
}


int overrideUpdate(int l, int r, int sl, int sr, int idx, int val) {
    if (l <= sl && r >= sr) {
        lazy[idx] = val;
        lazyType[idx] = 1;
        segtree[idx] = val;
        return segtree[idx];
    }
    if (r <= sl || l >= sr) { // not in update range
        return segtree[idx]; // MUST return segtree[idx] NOT inf for updates
    }
    pushDown(idx); // do this before anything otherwise nothing will be updated. . .
    int mid = (sl + sr) / 2;
    segtree[idx] = min(overrideUpdate(l, r, sl, mid, idx * 2, val),
                       overrideUpdate(l, r, mid, sr, idx * 2 + 1, val));
    return segtree[idx];
}


int query (int l, int r, int sl, int sr, int idx) {
    if (l <= sl && r >= sr) {
        return segtree[idx];
    }
    if (r <= sl || l >= sr) { // not in update range
        return INF;
    }
    pushDown(idx);
    int mid = (sr + sl) / 2;
    return min(query(l, r, sl, mid, idx * 2), query(l, r, mid, sr, idx * 2 + 1));
}


int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    for (int i = MN; i < MN * 2; i++) segtree[i] = INF;
    int N, Q;
    cin >> N >> Q;
    for (int i = 0; i < N; i++) cin >> segtree[i + MN]; // input
    for (int i = MN - 1; i > 0; i--) segtree[i] = min(segtree[i * 2], segtree[i * 2 + 1]); // build

    for (int i = 0; i < Q; i++) {
        int t, l, r, v;
        cin >> t >> l >> r;
        if (t == 1) {
            cin >> v;
            addUpdate(l - 1, r, 0, MN, 1, v);
        }
        else if (t == 2) {
            cin >> v;
            overrideUpdate(l - 1, r, 0, MN, 1, v);
        }
        else {
            cout << query(l - 1, r, 0, MN, 1) << endl;
        }
        if (i == 0) {
            // for (int j = 0; j < MN * 2; j++) {if (segtree[j] == INF && j[lazy] == 0) continue;cout << "segtree["<< j << "]\t:" << segtree[j] << "\t\tLazy: " << lazy[j] << " \t\tType "<< lazyType[j] << endl;}
        }
    }
    for (int j = 0; j < MN * 2; j++) {if (segtree[j] == INF && j[lazy] == 0) continue;cout << "segtree["<< j << "]\t:" << segtree[j] << "\t\tLazy: " << lazy[j] << " \t\tType "<< lazyType[j] << endl;}

    for (int i = 0; i < MN; i++) pushDown(i);
    for (int j = 0; j < MN * 2; j++) {if (segtree[j] == INF && j[lazy] == 0) continue;cout << "segtree["<< j << "]\t:" << segtree[j] << "\t\tLazy: " << lazy[j] << " \t\tType "<< lazyType[j] << endl;}

    return 0;
}
// You need to just AC more (this is now free motivation)


/*
10 10
1 2 3 4 5 6 7 8 9 10
1 3 7 10
2 4 9 20
1 2 8 37
2 6 10 90
1 1 7 34
3 4 7
1 4 4 124523
2 1 10 12
1 2 9 12253525
3 9 9

1   2   3   4   5   6   7   8   9   10
1   2   13  14  15  16  17  8   9   10
1   2   13  20  20  20  20  20  20  10
1   39  50  57  57  57  57  57  20  10
1   39  50  57  57  90  90  90  90  90
35  73  84  125 125 125 125 90  90  90
OUTPUT 57
35  73  84  124523 125 125 125 90  90  90
12  12  12  12  12  12  12  12  12  12
12 12253525 12253525 12253525 12253525 12253525 12253525 12253525 12253525 12
OUTPUT 12253537



10 6
1 2 3 4 5 6 7 8 9 10
1 3 7 10
2 4 9 20
1 2 8 37
2 6 10 90
1 1 7 34
3 4 7

1   2   3   4   5   6   7   8   9   10
1   2   13  14  15  16  17  8   9   10
1   2   13  20  20  20  20  20  20  10
1   39  50  57  57  57  57  57  20  10
1   39  50  57  57  90  90  90  90  90
35  73  84  91  91  124 124 90  90  90

*/



















// // https://dmoj.ca/problem/lazy
// // Testing grounds with less comments and no other outputs

// #include <bits/stdc++.h>
// using namespace std;
// #define int long long
// // NOTE mn is kinda not the maximum number it's the max size of the array, and half the max of the segtree
// int mn = 131072; // set to a 2^n later
// const int INF = 0x3f3f3f3f3f3f3f3f; // Balint said something about making a inf using a hex number, this one I think

// // pre define funcs
// int range_update (int, int, int, int, int, int, int, int, int[], int[], int[]); // intttttttttttttttttttttts
// int query(int, int, int, int, int, int, int[], int[], int[]);
// void propgate(int, int, int, int, int[], int[], int[]);

// int32_t main() {
//     // fill_n(segtree, mn, INF); // initalize to all INFs |vectors only
//     int N, Q, temp_builder, qtype; // Declearing stuff for stuff, wow I'm so good at documentation this is so descriptive
//     int l, r, v; // This is for the queries
//     scanf("%lld %lld", &N, &Q);
//     mn = pow(2, ceil(log2(N))); // Change the mn ?
//     int segtree[mn * 2]; // Back half is my og array
//     int lazy[mn * 2] = {}; // Lazy value of the tree, segtree[i] has a lazy value of lazy[i]
//     int lazy_type[mn * 2] = {}; // what type it is, type 1 should be addition, type 2 should be setting the value

//     for (int i = 0; i < mn*2; i++) { // pls work, oh its size is mn * 2, must be exact
//         segtree[i] = INF;
//     }
//     for (int i = 0; i < N; i++){ // scan in to the back half of the tree
//         scanf("%lld", &temp_builder);
//         segtree[mn + i] = temp_builder;
//     }

//     for (int i = mn - 1; i > 0; i--) { // build tree no recursion
//         segtree[i] = min(segtree[i * 2], segtree[i * 2 + 1]);
//     }


//     // INPUT should be fine, yes you have checked.
//     for (int i = 0; i < Q; i++) { // just going through

//         scanf("%lld", &qtype);
//         if (qtype == 1){ // add
//             scanf("%lld %lld %lld", &l, &r, &v);
//             range_update(1, 0, mn, l-1, r, v, 1, mn, segtree, lazy, lazy_type); // r+1 because it's suppose to be inclusive but it's not.
//         }
//         else if (qtype == 2) { // set val
//             scanf("%lld %lld %lld", &l, &r, &v);
//             range_update(1, 0, mn, l-1, r, v, 2, mn, segtree, lazy, lazy_type); // r+1 because it's suppose to be inclusive but it's not.
//         }
//         else { // qtype == 3
//             scanf("%lld %lld", &l, &r);
//             printf("%lld\n", query(1, 0, mn, l-1, r, mn, segtree, lazy, lazy_type));
//         }
//     }
//     return 0;
// }

// // Propgates the lazy value when they are needed
// // updates children values below the given value
// // doens't need to use recursion because a recursive function already calls it on everything needed

// // I don't think that this wil work because it doesn't account for time, and idk this is the only way I can think of
// // In theory I think that this will fail
// void propgate (int i, int segment_start, int segment_end, int mn, int segtree[], int lazy[], int lazy_type[]) {
//     int mid = (segment_start + segment_end) / 2;
//     if (lazy_type[i] == 1 or lazy_type[i] == 0) { // lazy_type[i] == 0 is temp so that it has a default type
//         segtree[i * 2] += lazy[i] * (mid - segment_start); // it's a child node that repersents [mid - segment_start]
//         segtree[i * 2 + 1] += lazy[i] * (segment_end - mid);
//         // It should be fine for the child's lazy_types to be 2, because then it's jus
//         // because then it should already be
//         lazy[i * 2] += lazy[i]; // update the next lazy value to send to it's children
//         // lazy_type[i * 2] = 1; // update the type of next lazy
//         lazy[i * 2 + 1] += lazy[i];
//         // lazy_type[i * 2 + 1] = 1; // doesn't need to change the value
//     }
//     if (lazy_type[i] == 2) { // Just set it to this
//         segtree[i * 2] = lazy[i]; // it's a child node that repersents [mid - segment_start]
//         segtree[i * 2 + 1] = lazy[i];
//         lazy[i * 2] = lazy[i]; // update the next lazy value to send to it's children
//         lazy_type[i * 2] = 2;
//         lazy[i * 2 + 1] = lazy[i];
//         lazy_type[i * 2 + 1] = 2; // it's now a full reset
//     }
//     lazy[i] = 0; // forgot this
//     lazy_type[i] = 0;
// }

// // index is where i am in the tree
// // segment_start - segmenet_end is the indices of the segment if they were on the array
// // left - right is the left and right of the update
// // value is the value that I'm increasing each element between l - r
// // Looks kinda like a query from segtree.py
// int range_update (int index, int segment_start, int segment_end, int left, int right, int value, int lazy_type1, int mn, int segtree[], int lazy[], int lazy_type[]) {
//     // if (lazy_type1 == 1 && left == 1 && right == 9)
//     //     cout << "Update running " << index << " segment is " << segment_start << "," << segment_end << " lr is "<< left  << ", " << right  << endl;
//     if ((left <= segment_start) && (segment_end <= right)){ // segment is fully contained
//         if (lazy_type1 == 1 || lazy_type1 == 0) { // add value
//             lazy[index] += value; // update lazy value
//             if (lazy_type[index] != 2) lazy_type[index] = lazy_type1;
//             // cout << "F1upd change val of segtree[" << index << "] from " << segtree[index] << " to " << segtree[index] + value * (segment_end - segment_start) << endl;
//             segtree[index] += value;
//             return segtree[index]; // return an updated value
//         }
//         else if (lazy_type1 == 2) { // set value
//             lazy[index] = value;
//             lazy_type[index] = lazy_type1;
//             return segtree[index] = value;
//         }
//     }
//     // This one has to come AFTER because = and =, makes it go back and forth between 2 values
//     if ((left >= segment_end) || (right <= segment_start)) { // segment is fully not contained (or is just len 1) nvm
//         return segtree[index];
//     }
//     // The main case
//     // segment is partially contained
//     int mid = (segment_start + segment_end) / 2;
//     propgate(index, segment_start, segment_end, mn, segtree, lazy, lazy_type); // update children nodes
//     int returned_left = range_update(index * 2, segment_start, mid, left, right, value, lazy_type1, mn, segtree, lazy, lazy_type); // left recursion
//     int returned_right = range_update(index * 2 + 1, mid, segment_end, left, right, value, lazy_type1, mn, segtree, lazy, lazy_type); // right recusion
//     segtree[index] = min(returned_left, returned_right); // It's a min segtree
//     return segtree[index]; // dont need it but it must be a int function for the other returns
// }


// // a little bit of copy and paste and code translation from segtree.py
// // returns the min of range [l - r)
// int query(int index, int segment_start, int segment_end, int left, int right, int mn, int segtree[], int lazy[], int lazy_type[]) {
//     if (left <= segment_start && segment_end <= right) {
//         return segtree[index]; // fully contained
//     }
//     if (right <= segment_start || left >= segment_end) {
//         return INF;
//     }
//     int mid = (segment_start + segment_end) / 2; // int div
//     propgate(index, segment_start, segment_end, mn, segtree, lazy, lazy_type);

//     int returned_left = query(index * 2, segment_start, mid, left, right, mn, segtree, lazy, lazy_type); // left recursion
//     int returned_right = query(index * 2 + 1, mid, segment_end, left, right, mn, segtree, lazy, lazy_type); // right recusion
//     return min(returned_left, returned_right);
// }



// /*
// 5 3
// 1 2 3 4 5
// 3 2 4
// 2 2 4 10
// 3 2 5

// */

// /*
// 10 10
// 1 2 3 4 5 6 7 8 9 10
// 1 3 7 10
// 2 4 9 20
// 1 2 8 37
// 2 6 10 90
// 1 1 7 34
// 3 4 7
// 1 4 4 124523
// 2 1 10 12
// 1 2 9 122535252324322343
// 3 9 9

// out :
// 91
// 122535252324322355


// 5 5
// 1 2 3 4 5
// 3 2 5
// 1 2 3 100
// 3 2 2
// 2 1 2 111
// 3 2 4


// out should be:
// 2
// 102
// 4
// */





















// // https://dmoj.ca/problem/lazy
// // This should work ?

// // Just writing everything in cpp, and not touching py to learn it not sure if that's a good method but oh well
// // Ah man this again and with cpp (◞‸◟；)
// // I don't segment tree well

// // Lazy, indexing should start at 1 like my last segment tree
// // Try to do [l - r) and then add 1 to the querys

// // Current Issuses - Idea might be wrong

// // Query is left exclusive, right inclusive (indexing is +1)

// // Notes to self:
// // Arrays decleared one after another have memory blocks right beside eachother
// // So if you over call a array (above it's size) IT WILL GO TO THE NEXT ARRAY AND THERE IS NO WARNING.
// // Reading is increasingly difficult also I can't spell propagate correctly

// #include <bits/stdc++.h>
// using namespace std;

// // NOTE mn is kinda not the maximum number it's the max size of the array, and half the max of the segtree
// int mn = 131072; // 2^17 because tree stuff, I was failing the last segtree for like a week because I didn't know about this
// const int INF = 0x3f3f3f3f; // Balint said something about making a inf using a hex number, this one I think

// // pre define funcs
// int range_update (int, int, int, int, int, int, int, int, int[], int[], int[]); // intttttttttttttttttttttts
// int query(int, int, int, int, int, int, int[], int[], int[]);
// void propgate(int, int, int, int, int[], int[], int[]);

// int main () {
//     int N, Q, temp_builder, qtype; // Declearing stuff for stuff, wow I'm so good at documentation this is so descriptive
//     int l, r, v; // This is for the queries
//     scanf("%d %d", &N, &Q);
//     mn = pow(2, ceil(log2(N))); // Change the mn ?
//     int segtree[mn * 2]; // Back half is my og array
//     int lazy[mn * 2] = {}; // Lazy value of the tree, segtree[i] has a lazy value of lazy[i]
//     int lazy_type[mn * 2] = {}; // what type it is, type 1 should be addition, type 2 should be setting the value

//     for (int i = 0; i < mn*2; i++) { // pls work, oh its size is mn * 2, must be exact
//         segtree[i] = INF;
//     }
//     cout << "New max is " << mn << endl;
//     for (int i = 0; i < N; i++){ // scan in to the back half of the tree
//         scanf("%d", &temp_builder);
//         segtree[mn + i] = temp_builder;
//     }

//     for (int i = mn - 1; i > 0; i--) { // build tree no recursion
//         segtree[i] = min(segtree[i * 2], segtree[i * 2 + 1]);
//     }


//     // for (int i = mn; i <= mn + N + 4; i++) { // this is the end
//     //     cout << segtree[i] << " ";
//     // }

//     // INPUT should be fine, yes you have checked.
//     for (int i = 0; i < Q; i++) { // just going through
//         cout << "Looking at ";
//         for ( int j = 0; j < mn*2; j ++ ){ // the segment tree im worried about debug
//             cout << segtree[j] << " ";
//         }
//         cout << endl;
//         cout << "Lazy at    ";
//         for ( int j = 0; j < mn*2; j ++ ){ // the segment tree im worried about debug
//             cout << lazy[j] << " ";
//         }
//         cout << endl;
//         cout << "Lazy type at";
//         for ( int j = 0; j < mn*2; j ++ ){ // the segment tree im worried about debug
//             cout << lazy_type[j] << " ";
//         }
//         cout << endl;

//         scanf("%d", &qtype);
//         if (qtype == 1){ // add
//             scanf("%d %d %d", &l, &r, &v);
//             range_update(1, 0, mn, l-1, r, v, 1, mn, segtree, lazy, lazy_type); // r+1 because it's suppose to be inclusive but it's not.
//         }
//         else if (qtype == 2) { // set val
//             scanf("%d %d %d", &l, &r, &v);
//             range_update(1, 0, mn, l-1, r, v, 2, mn, segtree, lazy, lazy_type); // r+1 because it's suppose to be inclusive but it's not.
//         }
//         else { // qtype == 3
//             scanf("%d %d", &l, &r);
//             printf("%d\n", query(1, 0, mn, l-1, r, mn, segtree, lazy, lazy_type));
//         }
//     }
//     cout << "Final segtree is " << endl;
//     for ( int j = 0; j < mn*2; j ++ ){ // the segment tree im worried about debug
//         cout << segtree[j] << " ";
//     }
//     cout << endl;
//     cout << "Lazy at\t\t";
//     for ( int j = 0; j < mn*2; j ++ ){ // the segment tree im worried about debug
//         cout << lazy[j] << " ";
//     }
//     cout << endl;
//     cout << "Lazy type at\t";
//     for ( int j = 0; j < mn*2; j ++ ){ // the segment tree im worried about debug
//         cout << lazy_type[j] << " ";
//     }
//     cout << endl;
//     return 0;
// }

// // Propgates the lazy value when they are needed
// // updates children values below the given value
// // doens't need to use recursion because a recursive function already calls it on everything needed

// // I don't think that this wil work because it doesn't account for time, and idk this is the only way I can think of
// // In theory I think that this will fail
// void propgate (int i, int segment_start, int segment_end, int mn, int segtree[], int lazy[], int lazy_type[]) {
//     // cout << "propgate sees the mn as " << mn << endl;
//     // cout << "Propgate is looking at index " << i << endl;
//     int mid = (segment_start + segment_end) / 2;
//     if (lazy_type[i] == 1 or lazy_type[i] == 0) { // lazy_type[i] == 0 is temp so that it has a default type
//         // cout << "Propagate is adding " << lazy[i] << " to " << i*2 << ", " << i*2+1 << endl;
//         cout << "P1 Changing val of segtree[" << i * 2<<"]: from " << segtree[i*2];
//         segtree[i * 2] += lazy[i] * (mid - segment_start); // it's a child node that repersents [mid - segment_start]
//         cout <<" to "<< segtree[i * 2] << endl;
//         cout << "P1 Changing val of segtree[" << i * 2 + 1<<"]: from " << segtree[i*2 + 1];
//         segtree[i * 2 + 1] += lazy[i] * (segment_end - mid);
//         cout << " to " <<segtree[i * 2 + 1] << endl;
//         // It should be fine for the child's lazy_types to be 2, because then it's jus
//         // because then it should already be
//         lazy[i * 2] += lazy[i]; // update the next lazy value to send to it's children
//         // lazy_type[i * 2] = 1; // update the type of next lazy
//         lazy[i * 2 + 1] += lazy[i];
//         // lazy_type[i * 2 + 1] = 1; // doesn't need to change the value
//     }
//     if (lazy_type[i] == 2) { // Just set it to this
//         // cout << "Propagate is updating " << i*2 << ", " << i*2+1 << " to " << lazy[i] << endl;
//         cout << "P2 Changing val of segtree[" << i * 2 << "]: from " << segtree[i*2];
//         segtree[i * 2] = lazy[i]; // it's a child node that repersents [mid - segment_start]
//         cout << " to " << segtree[i*2] << endl;
//         cout << "P2 Changing val of segtree[" << i * 2 + 1<<"]: from " << segtree[i*2 + 1];
//         segtree[i * 2 + 1] = lazy[i];
//         cout << " to " << segtree[i * 2 + 1] << endl;

//         lazy[i * 2] = lazy[i]; // update the next lazy value to send to it's children
//         lazy_type[i * 2] = 2;
//         lazy[i * 2 + 1] = lazy[i];
//         lazy_type[i * 2 + 1] = 2; // it's now a full reset
//     }
//     lazy[i] = 0;
//     lazy_type[i] = 0;
// }

// // index is where i am in the tree
// // segment_start - segmenet_end is the indices of the segment if they were on the array
// // left - right is the left and right of the update
// // value is the value that I'm increasing each element between l - r
// // Looks kinda like a query from segtree.py
// int range_update (int index, int segment_start, int segment_end, int left, int right, int value, int lazy_type1, int mn, int segtree[], int lazy[], int lazy_type[]) {
//     // cout << "Update running " << index << " segment is " << segment_start << "," << segment_end << " lr is "<< left  << ", " << right  << endl;
//     // cout << (left <= segment_start) << " and " << (segment_end >= right) << endl;
//     if ((left <= segment_start) && (segment_end <= right)){ // segment is fully contained
//         cout << value << " ADDING VALUE TO LAZY " << index << endl;
//         if (lazy_type1 == 1 || lazy_type1 == 0) { // add value
//             lazy[index] += value; // update lazy value
//             lazy_type[index] = lazy_type1;
//             cout << "F1upd change val of segtree[" << index << "] from " << segtree[index] << " to " << segtree[index] + value * (segment_end - segment_start) << endl;
//             return segtree[index] += value; // return an updated value, was still using addition, changed now to reflect the query type
//         }
//         else if (lazy_type1 == 2) { // set value
//             lazy[index] = value;
//             lazy_type[index] = lazy_type1;
//             cout << "F2upd change val of segtree[" <<index<<"] from"<<segtree[index] << " to " << value << endl;
//             return segtree[index] = value;
//         }
//         cout << "New lazy is now" << lazy[index] << endl;
//     }
//     // This one has to come AFTER because = and =, makes it go back and forth between 2 values
//     if ((left >= segment_end) || (right <= segment_start)) { // segment is fully not contained (or is just len 1) nvm
//         cout << "Update returning, OoR " << index << " segment is " << segment_start << "," << segment_end << " lr is "<< left  << ", " << right  << endl;
//         return segtree[index];
//     }
//     // The main case
//     // segment is partially contained
//     int mid = (segment_start + segment_end) / 2;
//     propgate(index, segment_start, segment_end, mn, segtree, lazy, lazy_type); // update children nodes
//     int returned_left = range_update(index * 2, segment_start, mid, left, right, value, lazy_type1, mn, segtree, lazy, lazy_type); // left recursion
//     int returned_right = range_update(index * 2 + 1, mid, segment_end, left, right, value, lazy_type1, mn, segtree, lazy, lazy_type); // right recusion
//     cout << "Changing the val of segtree[" << index << "]: " << segtree[index];
//     segtree[index] = min(returned_left, returned_right); // It's a min segtree
//     cout << " to " << segtree[index] << endl;
//     return segtree[index]; // dont need it but it must be a int function for the other returns
// }


// // a little bit of copy and paste and code translation from segtree.py
// // returns the min of range [l - r)
// int query(int index, int segment_start, int segment_end, int left, int right, int mn, int segtree[], int lazy[], int lazy_type[]) {
//     cout << "query running index " << index << " | segment is " << segment_start << "," << segment_end << " lr is "<< left  << ", " << right  << endl;
//     if (left <= segment_start && segment_end <= right) {
//         cout << "segment contains " << index << " at " << segtree[index] << endl;
//         return segtree[index]; // fully contained
//     }
//     if (right <= segment_start || left >= segment_end) {
//         cout << "Segment not contained fully " << index << endl;
//         return INF;
//     }
//     int mid = (segment_start + segment_end) / 2; // int div
//     propgate(index, segment_start, segment_end, mn, segtree, lazy, lazy_type);

//     int returned_left = query(index * 2, segment_start, mid, left, right, mn, segtree, lazy, lazy_type); // left recursion
//     int returned_right = query(index * 2 + 1, mid, segment_end, left, right, mn, segtree, lazy, lazy_type); // right recusion
//     return min(returned_left, returned_right);
// }



// /*
// 5 3
// 1 2 3 4 5
// 3 2 4
// 2 2 4 10
// 3 2 5

// */

// /*
// Time for my own tests :( AHHHHHHHHHHHHHHHHHHh

// 5 5
// 1 2 3 4 5
// 3 2 5
// 1 2 3 100
// 3 2 2
// 2 1 2 111
// 3 2 4


// out should be:
// 2
// 102
// 4


// 10 15
// 1 2 3 4 5 6 7 8 9 10
// 1 3 7 10
// 2 4 9 20
// 3 3 9
// 1 2 8 37
// 3 5 8
// 2 6 10 90
// 1 1 7 34
// 3 1 4
// 3 6 10
// 3 4 7
// 1 4 4 124523
// 2 1 10 12
// 3 4 4
// 1 2 9 122535252324322343
// 3 9 9

// out should be:
// 13
// 57
// 35
// 90
// 91 FAIL 101
// 12
// 122535252324322355 FAIL 12


//          1 2 3  4  5  6  7  8  9 10
// cur arr: 1 2 13 14 15 16 17 8  9 10
//          1 2 3  4  5  6  7  8  9 10
// cur arr: 1 2 13 20 20 20 20 20 20 10
// 13
//          1 2  3  4  5  6  7  8  9 10
// cur arr: 1 39 50 57 57 57 57 57 20 10
// 57
//          1 2  3  4  5  6  7  8  9  10
// cur arr: 1 39 50 57 57 90 90 90 90 90
//          1  2  3  4  5  6   7   8  9  10
// cur arr: 35 39 50 57 57 90 90 90 90 90

// 10 10
// 1 2 3 4 5 6 7 8 9 10
// 1 3 7 10
// 2 4 9 20
// 1 2 8 37
// 2 6 10 90
// 1 1 7 34
// 3 4 7
// 1 4 4 124523
// 2 1 10 12
// 1 2 9 122535252324322343
// 3 9 9

// out :
// 91 Fail
// 122535252324322355 Fail # Lazy block 12 is not being updated to the new number (segment )



// 10 20
// 32 436 3 54 2 7 3 6 4 3
// 3 4 9
// 2 3 5 23
// 1 3 5 5

// */
