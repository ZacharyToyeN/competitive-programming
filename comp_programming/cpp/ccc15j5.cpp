// https://dmoj.ca/problem/ccc15j5
// You need to just AC more (this is now free motivation)

// wow the question isn't unreasonable. . . 250 pieces of pie is kinda normal ?
// 250 mathematicians less so I guess.

// how is this dp? it just looks like some combinatorics or smt
// No long long because ans < 2^31

// I'm leaving all the comments to show how deranged I am

// Time complexity seems to be between O(NQ) and O(N^2Q) I'm not sure because there's a loop in the dp
// but it doesn't run that much?
#include <bits/stdc++.h>

using namespace std;
const int MN = 250 + 3;
int dp[MN][MN];

int main() {
    int people, pies;
    cin >> pies >> people; // Yes this is messed up and I accidently reversed it but it seems to work

    // OHHHHHHHHHHHHHHHHHHHHHHHHHhh
    // number of people, number of pies???
    // base of people = pies == 1
    // people > pies == 0

    // PIES |   1   2   3   4   5   6   7   8   9   10  11  12  13  14  15  16
    // -----+------------------------------------------------------------------
    // P 1  |   1   1   1   1   1   1   1   1   1   1   1   1   1   1   1   1
    // E 2  |   0   1   1   2   2   3   3   4   4   5   5   6   6   7   7   8
    // O 3  |   0   0   1   1   2   3   4   5   7   8   10  12  14  16  19  21
    // P 4  |   0   0   0   1   1   2   3   5   6   9   11  15  18  23  27  34
    // L 5  |   0   0   0   0   1   1   2   3   5   7   10  12
    // E 6  |   0   0   0   0   0   1   1   2   3   5   7   11  14  20  26  35
    //   7  |   0   0   0   0   0   0   1   1
    //   8  |   0   0   0   0   0   0   0   1

    // Ok so the dp state is the number of combinations possible with i pieces of pie and j people
    // The transition is
    //  - [i-1][j-1] // for 1 pie in the first place
    //  - [i-(people * n + 1)][j-1] // everyone has atleast n pies

    // 4 ppl, 12 pies
    // Is the sum of
    // 3 ppl, 11 pies
    // 3 ppl, 7 pies
    // 3 ppl, 3 pies
    // 10 + 4 + 1 = 15

    // for 1 person, with more than 1 pie, there are always just 1
    for(int i = 1; i < MN; i++) dp[1][i] = 1;
    // when people == pies there is only 1 distribution
    // for(int i = 1; i <= max(people, pies); i++) dp[i][i] = 1;

    for(int i = 2; i <= people; i++) {
        for(int j = i; j <= pies; j++) {
            // dp[i][j] += dp[i - 1][j - 1];
            int whyIamStillHere = j - 1;
            int whyPeople = i - 1;
            while(whyIamStillHere > 0) {
                 dp[i][j] += dp[whyPeople][whyIamStillHere];
                whyIamStillHere -= i;
            }
        }
    }

    // for(int i = 0; i <= people; i++) {
    //     for(int j = 0; j <= pies; j++) {
    //         cout << dp[i][j] << " ";
    //     }
    //     cout << endl;
    // }
    cout << dp[people][pies] << endl;


    // Seems like the pattern is there are n combinations 1, 1, 2, 3, 4, 5, 6 . . . + some extra
    // Missing 1 with 7 as the last number
    // 1 1 1 13
    // 1 1 2 12
    // 1 1 3 11
    // 1 2 2 11
    // 1 1 4 10
    // 1 2 3 10
    // 2 2 2 10
    // 1 1 5 9
    // 1 2 4 9
    // 1 3 3 9
    // 2 2 3 9
    // 1 1 6 8
    // 1 2 5 8
    // 1 3 4 8
    // 2 3 3 8
    // 2 2 4 8
    // 1 2 6 7
    // 1 3 5 7
    // 2 2 5 7
    // 1 4 4 7
    // 3 3 3 7
    // 1 3 6 6
    // 2 2 6 6
    // 1 4 5 6
    // 2 3 5 6
    // 3 3 4 6
    // 2 4 4 6
    // 1 4 4 5
    // 2 3 4 5

    // 1 1 1 12
    // 1 1 2 11
    // 1 1 3 10
    // 1 2 2 10
    // 1 1 4 9
    // 1 2 3 9
    // 2 2 2 9
    // 1 1 5 8
    // 1 2 4 8
    // 1 3 3 8
    // 2 2 3 8
    // 1 1 6 7
    // 1 2 5 7
    // 1 3 4 7
    // 2 3 3 7
    // 1 2 6 6
    // 1 3 5 6
    // 2 2 5 6
    // 1 4 4 6
    // 3 3 3 6
    // 3 3 4 5
    // 2 3 5 5
    // 1 4 4 5
    // 3 3 4 5
    // 3 4 4 4

    // 1 1 1 11
    // 1 1 2 10
    // 1 1 3 9
    // 1 2 2 9
    // 1 1 4 8
    // 1 2 3 8
    // 2 2 2 8
    // 1 1 5 7
    // 1 2 4 7
    // 1 3 3 7
    // 2 2 3 7
    // 1 1 6 6
    // 1 2 5 6
    // 1 3 4 6
    // 2 3 3 6
    // 2 2 5 5
    // 2 3 4 5
    // 1 4 4 5
    // 3 3 3 5
    // 3 3 4 4

    // 1 1 1 10
    // 1 1 2 9
    // 1 1 3 8
    // 1 2 2 8
    // 1 1 4 7
    // 1 2 3 7
    // 2 2 2 7
    // 1 1 5 6
    // 1 2 4 6
    // 1 3 3 6
    // 2 2 3 6
    // 1 2 5 5
    // 1 3 4 5
    // 2 3 3 5
    // 3 3 3 4

    // 1 1 1 9
    // 1 1 2 8
    // 1 1 3 7
    // 1 2 2 7
    // 1 1 4 6
    // 1 2 3 6
    // 2 2 2 6
    // 1 1 5 5
    // 1 2 4 5
    // 1 3 3 5
    // 2 2 3 5
    // 1 3 4 4
    // 2 3 3 4
    // 3 3 3 3


    // 1 1 1 8
    // 1 1 2 7
    // 1 1 3 6
    // 1 2 2 6
    // 1 1 4 5
    // 1 2 3 5
    // 2 2 2 5
    // 1 2 4 4
    // 1 3 3 4
    // 2 2 3 4
    // 2 3 3 3

    // 1 1 1 7
    // 1 1 2 6
    // 1 1 3 5
    // 1 2 2 5
    // 1 1 4 4
    // 1 2 3 4
    // 2 2 2 4
    // 1 3 3 3

    // 1 1 1 6
    // 1 1 2 5
    // 1 1 3 4
    // 1 2 2 4
    // 1 2 3 3
    // 2 2 2 3


    // 1 1 10
    // 1 2 9
    // 1 3 8
    // 2 2 8
    // 1 4 7
    // 2 3 7
    // 1 5 6
    // 2 4 6
    // 3 3 6
    // 2 5 5
    // 3 4 5
    // 4 4 4

    // 1 1 7
    // 1 2 6
    // 1 3 5
    // 2 2 5
    // 1 4 4
    // 2 3 4
    // 3 3 3



    // 1 1 1 1 8
    // 1 1 1 2 7
    // 1 1 1 3 6
    // 1 1 2 2 6
    // 1 1 1 4 5
    // 1 1 2 3 5
    // 1 2 2 2 5
    // 1 1 2 4 4
    // 1 1 3 3 4
    // 1 2 2 3 4
    // 2 2 2 2 4
    // 2 2 2 3 3

    // 1 1 1 1 7
    // 1 1 1 2 6
    // 1 1 1 3 5
    // 1 1 2 2 5
    // 1 1 1 4 4
    // 1 1 2 3 4
    // 1 2 2 2 4
    // 1 1 3 3 3
    // 1 2 2 3 3
    // 2 2 2 2 3

    // 1 1 1 1 6
    // 1 1 1 2 5
    // 1 1 1 3 4
    // 1 1 2 2 4
    // 1 1 2 3 3
    // 1 2 2 2 3
    // 2 2 2 2 2

    return 0;
}



/* findingCombos recursively


#include <bits/stdc++.h>
using namespace std;
const int people = 2;
const int pies = 5;

// distribution of pies
int distribute[people];

// Attempt to avoid duplicates
// Call by index, starting with the last index
// finds all combos that have i at the idx th index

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

*/