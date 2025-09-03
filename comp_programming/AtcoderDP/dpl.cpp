// https://dmoj.ca/problem/dpl
// It's just a theory, a game theory

// I'm stupid I thought that it was |X-Y| for some reason
// this probably makes it easier, but like it's dp so it's not easy

// what matters in the end is the difference is score
// states can be how many elements are in the array
// so for any sub array from i to j
// then "merging" them
// dp[0 to array size] would be the answer dp[0][N - 1]
// So storing the current X - Y should be done or maybe X and Y . . .


// dp is solving a problem but splitting it into smaller problems
// so if the array has a size of 1 then X - Y is equal to the single element
// if the array has a size of 2 then X - Y is the difference between the elements
// if the array has a size of 3 then it becomes more complex
// Taro goes first so he must choose element 1 or 3
// then Jin chooses one of the 2 elements not choosen by Taro
// then Taro takes the last element

// then working backwards because otherwise starting at 0, N
// since you can choose from both sides of the range (until it's capped at 0 or N-1)
// the tranistion should be coming from dp[i+1][j] and dp[i][j-1] but it should only be 1 value so they should be compared
// dp[i+1][j] because it would be like taking the left element at the start, and j-1 for taking the right most element at the start
// States with j > i should be ignored due to not being valid ranges
// Since the difference between x and y is already stored it (like dp[0][3] means that optimially played for the subarray 0 to 3, the value of X - Y is stored)
// dp[i] + dp[i+1][j] and dp[j] + dp[i][j-1]
// and then take the max of them for
// transition of dp[i][j] = max(arr[i] + dp[i+1][j], arr[j] + dp[i][j-1])
// but if (i == j) the dp[i][j] = arr[i]; (because it's a value of 1)
// when j is 0 it could be a problem because 0-1 will out of bounds, same with i = N-1

// should be max(arr[i] - dp[i+1][j], arr[j] - dp[i][j-1])
// because they switch, so it's truely the difference

// this relies on elements above and to the left
// so starting from the bottom
// and j moves left to right
// for (int i = N; i >= 0; i++) {
//  for (int j = i+1; j < N; j++) {


// so dp[i][j] for a list of 3 would be and that list is 7, 10, 3
// i| j 0   1   2
// 0|   7   3   4
// 1|   X   10  7
// 2|   XXXXX   3
// dp[1][2] = max(10 - 3, 3 - 10)
// dp[0][1] = max(10 - 7, 7 - 10)
// dp[0][2] = max(7 - 3, 3 - 3)
// so 4 ???

#include <bits/stdc++.h>
#define ll long long
#define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 3e3 + 3;

int arr[MN];
int dp[MN][MN];

int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N;
    cin >> N;
    for (int i = 0; i < N; i++) cin >> arr[i];
    for (int i = 0; i < N; i++) dp[i][i] = arr[i]; // subarr of 1 element is equal to itself

    for (int i = N-1; i >= 0; i--) {
        for (int j = i+1; j < N; j++) {
            dp[i][j] = max(arr[i] - dp[i+1][j], arr[j] - dp[i][j-1]);
        }
    }
    cout << dp[0][N-1] << endl;

    // for (int i = 0; i < N; i++) {
    //     for (int j = 0; j < N; j++) {
    //         cout << dp[i][j] << " ";
    //     }
    //     cout << endl;
    // }

    return 0;
}
// You need to just AC more (this is now free motivation)

/*
4
10 80 90 30

 |j 0   1   2   3
i|-----------------
0|  10  70  20  10 <- ans
1|      80  10  20
2|          90  60
3|              30

max(arr[i] - dp[i+1][j], arr[j] - dp[i][j-1])
dp[2][3] = max(90 - 30, 30 - 90) = 60
dp[1][2] = max(80 - 90, 90 - 80) = 10
dp[1][3] = max(80 - 60, 30 - 10) = 20
dp[0][1] = max(10 - 80, 80 - 10) = 70
dp[0][2] = max(10 - 10, 90 - 70) = 20
dp[0][3] = max(30 - 20, 20 - 30) = 10


10
100 1 100 1 100 1 100 1 100 1
*/