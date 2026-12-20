// TMACCs Weekly 2024/09/20, p4
// https://dmoj.ca/problem/bbc09d

// binary search? for Ylog(T) time?
// Precision...
#include <iostream>
#include <cmath>
#define int long long
using namespace std;

int P, Y, T;

int bin(int l=1, int r=ceil(T/Y)) {

    int mid = l + (r-l)/2; // add mid coins each time

    long double res = T;
    for(int i = 0; i < Y; i++) {
        res = ceil(res/(1+(long double)P/100))-mid;
    }
    // cout << "l:" << l <<" mid: " << mid << " r: " << r << " RES: " << res << endl;
    if(res == 0) return mid;
    if(r-l <= 1) {
        if(res < 0) return mid;
        else return r;
    }
    if(res > 0) return bin(mid, r);
    else return bin(l, mid);
}

int32_t main() {
    cin >> P >> Y >> T;
    cout << bin() << endl;

    return 0;
}
// You need to just AC more
// 9 10 10000000000000000
// 11 5 12629193345
// 62 2 23626942