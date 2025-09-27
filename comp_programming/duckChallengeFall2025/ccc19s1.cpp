#include <bits/stdc++.h>
using namespace std;

int h, v;
int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int arr[2][2] = {{1, 2},{3, 4}};
    
    string s;
    cin >> s;
    for(char c: s) {
        if(c == 'V') v^= 1;
        else h^= 1;
    }
    if(v == 1) swap(arr[0][0], arr[0][1]), swap(arr[1][0], arr[1][1]);
    if(h == 1) swap(arr[0][0], arr[1][0]), swap(arr[0][1], arr[1][1]);
    cout << arr[0][0] << " " << arr[0][1] << endl;
    cout << arr[1][0] << " " << arr[1][1] << endl;
    return 0;
}
