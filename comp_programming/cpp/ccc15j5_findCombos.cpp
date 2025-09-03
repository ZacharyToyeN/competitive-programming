#include <bits/stdc++.h>
using namespace std;
const int people = 2;
const int pies = 5;

// distribution of pies
int distribute[people];

/**
Attempt to avoid duplicates
Call by index, starting with the last index
finds all combos that have i at the idx th index
*/
int win(int arr[], int idx) {
    if(people == 1 && pies > 0) return 0;
    int totPi = 0, combos = 0;
    for(int i = 0; i < people; i++) totPi += arr[i];
    if(totPi > pies) return 0;

    if(idx == 0) { // base case?
        if(totPi < pies && arr[1] >= pies-totPi) {
            cout << "[" << pies-totPi << ", ";for(int i = 1; i < people; i++) cout << arr[i] << ", ";cout << "]" << endl;
            return 1;
        }
        else return 0;
    }

    for(int i = pies-people+1; i >= 1; i--) {
        // recuse to the next index
        if(idx != people - 1 && arr[idx] + i <= arr[idx + 1]) {
            arr[idx] += i;
            combos += win(arr, idx-1);
            arr[idx] -= i;
        }
        else if(idx == people - 1) {
            arr[idx] += i;
            combos += win(arr, idx-1);
            arr[idx] -= i;
        }
    }

    return combos;
}


int main() {
    int cnt = 0;
    if(people > pies)  {
        cout << 0 << endl;
        return 0;
    }
    if(people == 1) {
        cout << 1 << endl;
        return 0;
    }
    int number = win(distribute, people - 1);
    cout << "There are " << number << " combos for " << pies << " pies" << endl;


    // int num = 30;
    // for(int i = 1; i <= num-2; i++) {
    //     for(int j = i; j <= num-2; j++) {
    //         for(int k = j; k <= num-2; k++) {
    //             for(int l = k; l <= num-2; l++) {
    //                 if(i + j + k + l != num) continue;
    //                 if(i > j || j > k || k > l) continue;
    //                 cout << "["<< i << ", " << j << ", " << k << ", " << l << "]" << endl;
    //                 cnt++;
    //             }
    //         }
    //     }
    // }
    // cout << "There are " << cnt << " combos for " << num << " pies" << endl;
    return 0;
}