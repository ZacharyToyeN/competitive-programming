// https://dmoj.ca/problem/dmopc19c4p3
// dp of stock market (for . .. pool cues?)
// stores a max of 100 cues

// ok a dp with money and cues and months
// keeping the most amount of money and cues is good
// but money > cues

// dp is hard . . .
// I REALLY NEED TO WRITE STUFF OUT for this
// I spent to much time doing nothin

// Don't get what's wrong, lets do this your way editorial
// I swear I dealt with having 100 cues at max

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 1e4 + 4;
const int MC = 100; // max cues


// dp[i][j] has {money,  cues}
int dp[MN][MC+2]; // i is the month, j is . . .
int buyA[MN], buyP[MN], sellA[MN], sellP[MN]; // A for amount, S for sell price

int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, M;
    cin >> N >> M;
    for (int i = 1; i <= N; i++) cin >> buyA[i] >> sellA[i] >> buyP[i] >> sellP[i];
    // first month all number of cues are -INF, because they are impossible
    // init everything to
    for (int i = 0; i < MN; i++) {
        for (int j = 0; j < MC+2;j++) {
            dp[i][j] = -INF;
        }
    }
    dp[0][0] = 0; // expect for having 0 cues because thats the start point.

    for (int i = 1; i < N+1; i++) { // month number
        for (int j = 0; j < MC; j++) { // number of cues held
            // first cheapest way to buy up to j cues
            // It's possible to buy up to the min of (Number of cues held, buyable amount)
            for (int k = 0; k <= min(j, buyA[i]); k++) {
                // Last month having j-k cues, buy k cues and lose k * the buy price.
                int possible = dp[i-1][j-k] - k * buyP[i]; // last month having k cues, buy j-k cues and lose the buy cost * j-k
                // if (buyP[i] < sellP[i]) possible += (min(buyA[i]-(j-k), min(sellA[i], k))) * (sellP[i]-buyP[i]); // if you make money buy buying and selling the same number of cues, then do that to the max
                dp[i][j] = max(dp[i][j], possible); //  last month with k cues, buy k
            }
            // then most money possible while having j cues in the ith month
            // It's possible to sell up to the min of (maxing outholding capacity, sellable amount)
            for (int k = 0; k <= min(MC-j, sellA[i]); k++) {
                // last month having k more cues, sell k cues to get down to j cues, and gain k * sell price money
                int possible = dp[i-1][j+k] + k * sellP[i];
                // if (buyP[i] < sellP[i]) possible += (min(buyA[i], min(sellA[i]-(k-j), j))) * min(k-j, sellP[i]-buyP[i]);
                dp[i][j] = max(dp[i][j], possible);

            }
            dp[i][j] = dp[i][j] - j*M; // last month - cues * upkeep cost
        }
    }
    int answer = 0;
    for (int i = 0 ; i < MC; i++) {
        answer = max(answer, dp[N][i]);
    }

    // for (int i = 0 ; i < N+1; i++) {
    //     for (int j = 0 ; j < 10; j++) {
    //         cout << dp[i][j] << " " ;
    //     }
    //     cout << endl;
    // }
    cout << answer << endl;
    return 0;
}
// You need to just AC more (this is now free motivation)

/*
3 1
5 3 1 2
3 4 3 2
1 5 2 10

35



3 100
2 2 100 1
10 5 100 1
1 5 10000 1

0



Without buy sell same day
0 -1061109567 -1061109567 -1061109567 -1061109567 -1061109567 -1061109567 -1061109567 -1061109567 -1061109567
0 -2 -4 -6 -8 -10 -12 -1061109568 -1061109569 -1061109570
0 -3 -6 -9 -12 -15 -18 -22 -26 -30
35 31 26 21 16 11 0 -11 -22 -33
*/