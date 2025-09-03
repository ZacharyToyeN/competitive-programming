// solution tester for https://dmoj.ca/problem/lazy
// a for loop
// Just making sure that this isn't wrong for testing
#include <bits/stdc++.h>
using namespace std;
#define int long long
const int INF = 0x3f3f3f3f3f3f3f3f; // Balint said something about making a inf using a hex number, this one I think

int32_t main() {
    int N, Q, temp_builder, qtype;
    int l, r, v;
    scanf("%lld %lld", &N, &Q);
    int arr[N] = {};
    for (int i = 0; i < N; i++){ // scan in the array
        scanf("%lld", &temp_builder);
        arr[i] = temp_builder;
    }
    for (int z = 0; z < Q; z++) {
        for (int j = 0; j < N; j ++ ){
            // cout << arr[j] << " ";
        }
        // cout << endl;
        scanf("%lld", &qtype);
        if (qtype == 1){ // add
            scanf("%lld %lld %lld", &l, &r, &v);
            for (int i = l-1; i < r; i ++) {
                arr[i] += v;
            }
        }
        else if (qtype == 2) { // set val
            scanf("%lld %lld %lld", &l, &r, &v);
            for (int i = l-1; i < r; i ++) {
                arr[i] = v;
            }
        }
        else { // qtype == 3
            scanf("%lld %lld", &l, &r);
            int min = INF;
            for (int i = l-1; i < r; i ++) {
                if (arr[i] < min) min = arr[i];
            }
            printf("%lld\n", min);
        }

    }

    return 0;
}
/*
10 15
1 2 3 4 5 6 7 8 9 10
1 3 7 10
2 4 9 20
3 3 9
1 2 8 37
3 5 8
2 6 10 90
1 1 7 34
3 1 4
3 6 10
3 4 7
1 4 4 124523
2 1 10 12
3 4 4
1 2 9 122535252324322343
3 9 9

*/