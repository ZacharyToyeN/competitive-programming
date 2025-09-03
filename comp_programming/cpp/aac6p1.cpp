// TMACCs Weekly 2024/09/27, p4
// https://dmoj.ca/problem/aac6p1
#include <iostream>
using namespace std;
typedef long long ll;

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    ll N, K;
    cin >> N >> K;
    // never no good routine??
    // let s = sum(1 - (N-1)) and l = (K-K%s)+ large # divisible by K
    // print 1 ... N-1 and l
    for(int i = 1; i <= N-1; i++) cout << i << " ";
    cout << (K-(((N-1)*N)/2)%K)+K*((int)1e7/(int)K) << endl; // I FORGOT THE FORMULA....

    return 0;
}
// You need to just AC more