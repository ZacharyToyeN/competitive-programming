// https://dmoj.ca/problem/ccc20s1

// Does setprecision(999) break it? Nope!
#include <bits/stdc++.h>

using namespace std;
const int MN = 1e5 + 4;
pair<int, int> arr[MN];

int main() {
    int N;
    double ans = 0;
    cin >> N;
    for(int i = 0; i < N; i++) {
        cin >> arr[i].first >> arr[i].second;
    }
    sort(arr, arr + N);

    auto[t, d] = arr[0];
    for(int i = 1; i < N; i++) {
        auto[t2, d2] = arr[i];
        ans = max((double)abs(d2 - d)/(double)(t2 - t), ans);
        t = t2;
        d = d2;
    }
    cout << fixed << setprecision(999) << ans << endl;
    return 0;
}