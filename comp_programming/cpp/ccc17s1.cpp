// https://dmoj.ca/problem/ccc17s1
//9:53pm

#include <bits/stdc++.h>

using namespace std;

int arr[(int)1e5 + 5];

int main() {
    cin.sync_with_stdio(0);
    cin.tie(0);
    int N;
    cin >> N;
    for(int i = 0; i < N; i++) cin >> arr[i];
    int a = 0, b = 0, d = 0;
    for(int i = 0; i < N; i++) {
        int c;
        cin >> c;
        b+=c;
        a+=arr[i];
        if(a==b) {
            d = i+1;
        }
    }
    cout << d << endl;

    return 0;
}
// You need to just AC more