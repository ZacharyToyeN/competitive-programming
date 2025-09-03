// https://dmoj.ca/problem/ccc16s4

// Ha ha me finding dp states and transitions funny joke
// Suffering is my middle name

// What I want to happen

// combinable[l][r] is the l to r rice ball combinable?
// 1 1      YES
// 1 0 1    YES
// 1 3 2 1  NO

// prefix[r] - prefix[l] sum of [l-r) right exclusive
// subSum[i][j] is the sum of the sub array [i - j) right exclusive
// dp[i][j] is the min cost to merge elements [i - j) right exclusive

#include <bits/stdc++.h>
#define ll long long
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 400 + 5;

bool combinable[MN][MN];
ll prefix[MN], arr[MN];
ll subSum[MN][MN], dp[MN][MN];

int main () {
    cin.sync_with_stdio(0); cin.tie(0);
    ll N;
    cin >> N;
    for (ll i = 0; i < N; i++){
        cin >> arr[i];
        prefix[i] = arr[i];
        if (i) prefix[i] += prefix[i-1]; // Edge case of i = 0
    }
    // Look at all subarrays to see if they are combinable
    for (ll i = 0; i < N; i++) {
        for(ll j = i + 1; j < N; j++) {
            if (j - i == 2) {

            }
        }
    }

    return 0;
}