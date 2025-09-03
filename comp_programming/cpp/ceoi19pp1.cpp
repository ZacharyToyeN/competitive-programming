// https://dmoj.ca/problem/ceoi19pp1

// Time complexity is O(N^2 + M^2) ?
// Space complexity is O(h + v + max(h, v)) for the unordered_map ?
// get all the differences then compare, all differences.
// need to have a dictonary for this or hashmap?

#include <bits/stdc++.h>
#define ll long long
#define endl "\n"
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 1500 + 5;
vector<int> diff_n;

int valX[MN], valY[MN], total;
std::unordered_map<int, int> differences; // at differences[i] there are j differences with a value of i
int main () {
    cin.sync_with_stdio(0); cin.tie(0);
    int h, v;
    cin >> h >> v;
    for (int i = 0; i < h; i++) {
        cin >> valX[i];
        for (int j = 0; j < i; j++) { // for everything below it check differences
            int difference = valX[i] - valX[j];
            differences[difference]++;
        }
    }
    // Then check x values differences against the y differences that are in differences;
    // eg if there is a difference of 12 then add differences[12] to the total
    for (int i = 0; i < v; i++) {
        cin >> valY[i];
        for (int j = 0; j < i; j++) {
            int difference = valY[i] - valY[j];
            total += differences[difference];
        }
    }
    cout << total << endl;

    return 0;
}

