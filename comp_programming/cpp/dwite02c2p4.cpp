// TMACCs Weekly 2024/09/20, p5
// https://dmoj.ca/problem/dwite02c2p4

// Always store the 5 best paths in dp. Sort them every time.
#include <iostream>
#include <algorithm>
#define int long long
using namespace std;

const int MN = 304;

int money[MN][MN], arr[MN][6], arr2[MN][6];
int temp[10];

int32_t main() {
    int N;
    cin >> N;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            cin >> money[i][j];
        }
    }


    arr2[0][0] = money[N-1][0];
    for(int i = 1; i < N; i++) {
        arr2[i][0] = arr2[i-1][0] + money[N-1][i];
    }

    for(int i = N-2; i >= 0; i--) {
        for(int k = 0; k < 5; k++) arr[0][k] = arr2[0][k] + money[i][0];
        // for(int k = 0; k < 5; k++) cout << arr[0][k] << " ";
        // cout << endl;


        for(int j = 1; j < N; j++) {
            for(int k = 0; k < 5; k++) {
                temp[k] = max(arr2[j][k], arr[j-1][k]);
            }
            sort(temp, temp + 5);
            for(int k = 0; k < 5; k++) arr[j][k] = temp[k] + money[i][j];
        }
        for(int j = 0; j < N; j++) {
            cout << arr[i][0] << " ";
        }
        cout << endl;
        swap(arr, arr2);
    }

    for(int i = 0; i < 5; i++) {
        cout << arr[N-1][i] << endl;
    }

    return 0;
}
// You need to just AC more
/*
8
4 3 1 0 0 5 12 10
5 3 12 0 0 1 4 3
1 10 3 0 0 2 12 3
4 4 4 4 4 4 0 0
3 1 12 0 0 25 2 0
0 4 5 7 7 7 4 5
4 6 9 1 0 0 0 12
12 2 1 6 0 0 1 2
*/