// https://codeforces.com/contest/2167/problem/E
// Sort n, then iterate over it checking behind and ahead of you.
// Store only the best k answers
// Takes nlogn + x + k time. 1e9 is kinda close
#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MOVES[4][2] = {{0,1},{0,-1},{1,0},{-1,0}};
const int MN = 2e5+5;
const int MOD = 1e9 + 7;

int arr[MN];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int T;
    cin >> T;
    for(int t = 0; t < T; t++) {
        int n, k, x;
        cin >> n >> k >> x;
        for(int i = 0; i < n; i++) cin >> arr[i];
        sort(arr, arr+n);

        priority_queue<pair<int, int>> pq;
        int l = -1, r = 0;
        for(int i = 0; i <= x; i++) {
            if(l == -1) pq.push({(arr[r]-i)*-1, i});
            else if(r >= n) pq.push({(i-arr[l])*-1, i});
            else if (i-arr[l] < arr[r]-i) pq.push({(i-arr[l])*-1, i});
            else pq.push({(arr[r]-i)*-1, i});
            // cout << "at i: "<< i << " pq top is: " << pq.top().first << ", " << pq.top().second << " l: " << l << " r: " << r <<" arrl: " << arr[l] << " arrr: " << arr[r]  << endl;
            if(pq.size() > k) pq.pop(); // dont need answers past k
            while(i == arr[r]) {
                l++;
                r++;
            }
        }
        for (int i = 0; i < k; i++) {
            // cout << pq.top().first << ", " << pq.top().second << endl;
            arr[i] = pq.top().second*-1;
            pq.pop();
        }
        sort(arr, arr+k);
        for(int i = k-1; i >= 0; i--) cout << arr[i]*-1 << " ";
        cout << endl;
    }

    return 0;
}
// You need to just AC more
// 0 1 2 3 4
// n n n . n
// 0 0 1 1 0