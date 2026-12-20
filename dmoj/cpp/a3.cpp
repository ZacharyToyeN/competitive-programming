// TMACCs Weekly 2024/09/27, p3
// https://dmoj.ca/problem/a3

// Only the last 3 digits really matter for the last 3 digits of the number cubed
// A simple python script finds 192, 442, 692, 942
// I can't read... damn :(
#include <iostream>
#include <cmath>
typedef long long ll;
using namespace std;

int nums[5] = {192, 442, 692, 942};
ll arr[100];
int main() {
    int t;
    cin >> t;
    for(int i = 0; i < 4; i++) arr[i] = nums[i];
    for(int i = 4; i < 81; i++) {
        arr[i] = floor(i/4)*1000 + nums[i%4];
    }
    for(int _ = 0; _ < t; _++) {
        ll k;
        cin >> k;
        k--;
        // bin search?
        int l = 0, r = 80, mid;
        while(l <= r) {
            mid = (l+r)/2;
            if(arr[mid] < k) l = mid + 1;
            else r = mid -1;
        }
        if(arr[mid] > k) cout << arr[mid];
        else cout << arr[mid+1];
        cout << endl;
    }

    return 0;
}
// You need to just AC more
