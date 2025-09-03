// https://dmoj.ca/problem/ccc02s4
// no template again
// can't see the dp

// at dp[i][j] is the lowest amount of time it would take to get i people to the otherside
// with j people moved in the last move.

// The dp needs to go upto Q + M because yea. . . . reasons?
#include <iostream>
#include <vector>
using namespace std; // doesn't work half the time
const int INF = 0x3f3f3f3;
const int MN = 105; // does const matter for cp ? faster but does that matter so much?

string names[MN];
int times[MN];
vector<string> best[MN][MN]; // answer
int dp[MN][MN]; // time could be dp[MN][21];
int M, Q;

// I can do this because max of 100
int maxl(int l, int r) { // [l-r)
    int highest = -1;
    for(int i = l; i < r; i++) if(times[i] > highest) highest = times[i];
    return highest;
}
// returns the lowest and the idx of the lowest
pair<int, int> minl(int r) { // row
    int lowest = INF, idx = -1;
    for(int i = 1; i <= M; i++) {
        if (dp[r][i] < lowest) {
            lowest = dp[r][i];
            idx = i;
        }
    }
    return {lowest, idx};
}

string named(int l, int r) {
    // cout << l << " " << r << endl;
    string nameslist = ""; // List of names
    for(int i = l; i < r; i++) {
        nameslist += names[i];
        if(i != r) nameslist += " ";
    }
    // cout << "nameslist " << nameslist << endl;
    return nameslist;
}

int main() {

    cin >> M >> Q;
    for (int i = 0; i < Q; i++) cin >> names[i] >> times[i];
    for(int i = 0; i < MN; i++) for(int j = 0; j < MN; j++) dp[i][j] = INF;

    for(int i = 0; i < Q+M; i++) { // lowest cost to get to the ith person
        for(int j = 1; j <= M; j++) { // taking j people
            if(i-j < 0) continue;
            dp[i][j] = maxl(i-j, i);
            if(i == j) {
                best[i][j].push_back(named(i-j, i));
                // cout << "i,j " << i << " " << j << ": " << best[i][j][0] << endl;
                continue;
            }
            dp[i][j] += minl(i-j).first;
            best[i][j] = best[i-j][minl(i-j).second];
            // cout << "The best was " << minl(i-j).second << endl;
            // cout << "at: " << i << " " << j << " has a len of " << best[i][j].size() << endl;
            best[i][j].push_back(named(i-j, i));
            // cout << "at2: " << i << " " << j << " has a len of " << best[i][j].size() << endl;
        }
    }

    cout << "Total Time: " << minl(Q).first << endl;
    for(string str: best[Q][minl(Q).second]) {
        cout << str << endl;
    }

    return 0;
}

/*
1 5 5 3 3
|   |   |
*/