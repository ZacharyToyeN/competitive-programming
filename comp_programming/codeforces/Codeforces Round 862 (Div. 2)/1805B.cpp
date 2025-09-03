// https://codeforces.com/contest/1805/problem/D

// string?

#include <bits/stdc++.h>
#define ll long long
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 1e5+5;

char str_arr[MN];
int n, t;
int main () {
    cin.sync_with_stdio(0); cin.tie(0);
    cin >> t;
    for(int z = 0; z < t; z++){
        cin >> n;
        char lowest = 'z';
        int index = -1;
        for (int i = 0; i < n; i++){
            cin >> str_arr[i];
            if (str_arr[i] <= lowest) { // hope this works
                lowest = str_arr[i]; // this is the one I'm moving to the front
                index = i;
            }
        }

        cout << lowest; // print the lowest
        for(int i = 0; i < n; i++){
            if (i != index) cout << str_arr[i];
        }
        cout << "\n";

    }

    return 0;
}

/*
4
3
cba
4
acac
5
abbcb
4
aaba

*/