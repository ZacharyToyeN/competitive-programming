// https://dmoj.ca/problem/seed2

// flushing?
// change to ll
#include <iostream>
#include <string>
typedef long long ll;
using namespace std;

int32_t main() {
    cin.sync_with_stdio(0);
    cin.tie(0);
    ll l = 1, h = (ll)2e9;
    ll mid = (h+l)/2;
    while(l < h) {
        string ans;
        cout << mid << endl;
        cout.flush();
        cin >> ans;
        if(ans == "OK") break;
        if(ans == "SINKS") l = mid+1;
        if(ans == "FLOATS") h = mid;
        mid = (l+h)/2;
    }
    return 0;
}