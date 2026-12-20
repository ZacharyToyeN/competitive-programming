// https://dmoj.ca/problem/tcc1p4

// 1s are turn back points
// 2s can't be starts if there are numbers of both sides of it.
// All odd numbers are turning points, where eventually you won't be able to go past that point.
// All even numbers must be pasted through twice

// atttempt sub1/2

// IDK about p3

#include <bits/stdc++.h>
#define int long long
using namespace std;
const int MN = 1e6 + 6;


int arr[MN];
bool possible[MN];
vector<int> ans;

int32_t main() {
    cin.sync_with_stdio(0);
    cin.tie(0);
    int N, K;
    cin >> N >> K;
    int turn = 0;
    for(int i = 0; i < N; i++) {
        cin >> arr[i];
        if(arr[i] % 2 == 1) turn ++;
    }
    // count turning points, but like order matters so this probably doesn't work
    int one = false;
    for(int i = 0; i < N; i++) {
        if(arr[i] == 1) {
            if(one) break;
            one = true;
        }
        if(arr[i] % 2 == 0) {
            if(turn % 2 == 0) ans.push_back(i);
        }
        else {
            if((turn+1) % 2 == 0) ans.push_back(i);
        }
    }
    cout << ans.size() <<endl;
    for(int i: ans) {
        cout << i << " ";
    }
    cout << endl;




    return 0;
}