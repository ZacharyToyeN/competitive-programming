// TMACCs Weekly 2024/09/20, p3
// https://dmoj.ca/problem/bbc09d

// forgor overflow and sorting, oops
#include <iostream>
#include <algorithm>
#define int long long
using namespace std;

const int MN = 1e5 + 5;
const int MOD = 10007;

int arr[MN];

int32_t main() {
    int N;
    cin >> N;
    for(int i = 0; i < N; i++) cin >> arr[i];
    sort(arr, arr + N);
    int ans = 0;
    for(int i = 0; i < N; i++) ans = (ans + (arr[i] * arr[N-i-1]) % MOD) % MOD;
    cout << ans << endl;

    return 0;
}
// You need to just AC more
