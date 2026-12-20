// https://dmoj.ca/problem/hhpc1p2
// didn't think of psa for the last position
// Time Complexity (N + Q) I think

#include <bits/stdc++.h>

using namespace std;
const int MN = 1e6 + 5;
const int INF = 0x3f3f3f3f;

int arr[MN];
int zeroPsa[MN]; // 1 based indexing
// lastPos[i] is the last position (before i) that contains -arr[i]
// pos[i] contains the index of the idx in arr that is i
// neg[i] contains the index of the idx in arr that is -i
int lastPos[MN], pos[MN], neg[MN], maxPrefix[MN], same[MN], chain[MN];

int main() {
    int N, Q;
    cin >> N >> Q;
    for(int i = 0; i < N; i++) {
        cin >> arr[i];
        if(arr[i] == 0) zeroPsa[i+1]++;
        zeroPsa[i+2] = zeroPsa[i+1];
    }
    memset(pos, -1, sizeof(pos));
    memset(neg, -1, sizeof(neg));
    memset(lastPos, -1, sizeof(lastPos));
    for(int i = 0; i < N; i++) {
        if(arr[i] > 0) {
            lastPos[i] = neg[arr[i]];
            pos[arr[i]] = i;
        }
        else {
            lastPos[i] = pos[abs(arr[i])];
            neg[abs(arr[i])] = i;
        }
    }
    maxPrefix[0] = -1; // there can't be a number that is -a before 0
    for(int i = 1; i < N; i++) {
        maxPrefix[i] = max(maxPrefix[i - 1], lastPos[i]);
    }


    // check if they are all the same
    for(int i = 1; i < N; i++) {
        same[i] = arr[i] - arr[i-1];
    }
    int num = 0, cnt = 0;
    for(int i = 1; i < N; i++) {
        if(arr[i] != arr[i-1]) cnt++;
        chain[i] = cnt;
    }


    for(int i = 0; i < Q; i++) {
        bool good = false;
        int l, r;
        cin >> l >> r;
        l--;
        r--;
        // If there is a 0 in the interval
        if(zeroPsa[r+1] - zeroPsa[l] > 0) good = true;
        if(maxPrefix[r] >= l) {
            good = true;
        }
        if(chain[r]-chain[l] == 0) good = true;

        if(good) cout << "YES" << endl;
        else cout << "NO" << endl;
    }

    // cout << "chain: ";
    // for(int i = 0; i < N; i++) {
    //     cout << maxPrefix[i] << " ";
    // } cout << endl;


    return 0;
}
// You need to just AC more
/*
6 4
1 0 3 4 5 0
1 6
1 5
3 5
3 4
*/


// // https://dmoj.ca/problem/hhpc1p2
// // Currently O(NQlogN)
// // Because there's mutliplication, just try to use times 0
// // addition is only there to get to 0
// // there is probably a fast way, but the goal is
// // Find if there are 2 numbers that add to 0 in the interval OR a 0 in the interval, if so then it works, else it doesn't.


// // Idea:
// // if in the interval there are x and -x OR 0 OR all values in[l, r] are the same then it works
// // Needs to be O(NQ), currently O(NQlogN)

// // O(NlogN + NQ) I think, though memory usage is quite high
// // For every element in the array (a), find the closest value to it on the left and right sides that is -a.
// // Then for every query for [l, r] (i) check if closest -arr[i] to the left or right is within [l, r].

// #include <bits/stdc++.h>

// using namespace std;
// const int MN = 1e6 + 5;
// const int INF = 0x3f3f3f3f;

// int arr[MN];
// vector<int> neg[MN], pos[MN]; // positive and negative indexing for the value i?

// // Searching
// // [l,r)
// int inverseL[MN], inverseR[MN];
// void binSearch(int idx) {
//     // cout << "START " << idx << endl;
//     int num = arr[idx];
//     vector<int> search;
//     if(num > 0) search = neg[abs(num)];
//     else search = pos[abs(num)];
//     if(search.size() == 0) {
//         inverseL[idx] = -INF;
//         inverseR[idx] = INF;
//         return;
//     }
//     int left = 0, right = search.size()-1;
//     int mid = right / 2;
//     while(left < right) {
//         if(search[mid] < num) right = mid;
//         if(search[mid] > num) left = mid + 1;
//         mid = (left + right) / 2;
//     }
//     if(search[mid] < idx) {
//         inverseL[idx] = search[mid];
//         if(mid != search.size() - 1) inverseR[idx] = search[mid+1];
//         else inverseR[idx] = INF;
//     }
//     else {
//         inverseR[idx] = search[mid];
//         if(mid != 0) inverseL[idx] = search[mid-1];
//         else inverseL[idx] = -INF;
//     }
//     // cout << inverseL[idx] << " " << inverseR[idx] <<endl;
// }

// int main() {
//     int N, Q;
//     cin >> N >> Q;
//     for(int i = 0; i < N; i++) {
//         cin >> arr[i];
//         if(arr[i] > 0) pos[abs(arr[i])].push_back(i);
//         if(arr[i] < 0) neg[abs(arr[i])].push_back(i);
//     }
//     for(int i = 0; i < N; i++) binSearch(i);

//     for(int q = 0; q < Q; q++) {
//         int l, r;
//         bool possible = false;
//         cin >> l >> r;
//         l--;
//         int val = arr[l];
//         bool same = true;
//         // Start with brute force + bin search
//         for(int i = l; i < r; i++) {
//             if(arr[i] == 0) {
//                 possible = true;
//                 break;
//             }
//             if((inverseL[i] >= l && inverseL[i] < r)|| (inverseR[i] >= l && inverseR[i] < r)) {
//                 possible = true;
//                 break;
//             }
//             if(arr[i] != val) same = false;
//         }

//         if(possible || same) cout << "YES" << endl;
//         else cout << "NO" << endl;
//     }

//     return 0;
// }

 /*
6 5
-2 3 3 3 2 0
1 6
2 3
3 5
1 5
1 4


6 1
-2 3 3 3 2 0
1 4



10 1
-1 -2 -3 3 2 1 4 4 4 4
4 4
*/