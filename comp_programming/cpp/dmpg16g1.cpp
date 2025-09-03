// https://dmoj.ca/problem/dmpg16g1

// wait hold up
// 1, 1, 1, 1, 1, 1
// hi will be
// 6? nah its 9
// 3 * 3 is better than 2*2*2

// the case 1 1 1 1 1 [n]
// 3 * 2 * n > 2 * 2 * n+1

// Does the same thing work for 4? 5? 6?
// 4 is worse than 3 because its just 2*2
// 5 is worse because 3 * 2 > 5 with same cost
// 6 is worse because 3 * 3 > 6
// so all other numbers are probably worse


// for 1 one just increment to the lowest n
// for 2 ones add a *2
// for 3 ones add a *3
// for 4 ones add *2 *2
// for 5 ones add *2 *3
// for 6 ones add *3 *3
// for 7 ones add *2 *2 *3
// for 8 ones add *2 *3 *3
// guessing 9 is 3^3, 10 is 2^2*3^2, 11 is 2*3^3, 12 is 3^4, 13 is 2^2*3^3

// there is a pattern i just dont know how to impelent it
// If possible never increment the lowest number in the array instead multiple total by 2 or 3

// if there are 2s then if makes 3s more effective
// eg components are 10 ones, 2, and 9
// then it's better to do 9*(2+1)*3^3 than 9*2^2*3^3
// becauses 3s > 2s unless you have 1 left over then its better to change 1 three into 2 twos and not have leftover.

// andddd it fails against 2 2 2 1 1 1 1
// tries 3*3*3
// should be 2*2*3*3


// Best I can think of is lowest: sum everything except 1s
// highest: get number of ones, for every 2 add 1 to make 3s, then use the rest of the 1s to make threes, if there is a leftover 1, convert one 3 and the extra 1 to 2 twos
// then multiple everything


#include <bits/stdc++.h>
#define ll long long
#define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 1e5 + 5;
const int MOD = 1e9 + 7;

int comps[MN];
int multiply[MN]; // high explosion

int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, low = 0, ones = 0, sudoThrees = 0, natTwos = 0;
    cin >> N;
    for (int i = 0; i < N; i++) cin >> comps[i];
    sort(comps, comps+N); // sort the array
    for(int i = 0; i < N; i++) {
        if(comps[i] != 1) low = (low + comps[i]) % MOD; // probably need to mod because its a max of 1e8 but whatever I'm redundant
        else ones++;
        if(comps[i] == 2) natTwos++;
    }
    // stupid naming but from [onesEnd - N-1]
    int onesEnd = ones; // whoops messed with ones
    // can't visualize so copy the array for extra inefficencies
    for(auto i = ones; i < N; i++) multiply[i-ones] = comps[i];

    sudoThrees = min(ones, natTwos); // natural 2 to 3 conversion.
    ones -= min(ones, natTwos);


    int numTwos = 0, tot = 1, numThrees = ones / 3;
    ones %= 3;
    if(ones == 2) {
        numTwos++;
        ones -= 2;
    }
    // adversion to having left overs
    if(ones && sudoThrees) {
        ones = 0;
        sudoThrees--;
        numTwos++; // turning a sudo 3 + spare 1 to 1 two (I believe this is better than the next if for optimal total)
    }
    if(ones && numThrees) {
        ones = 0;
        numThrees--;
        numTwos+=2; // turning spare 1 + one 3 to 2 twos
    }
    // cout << "tot is " << tot << endl;
    if(ones % 2 == 1) multiply[0]++; // if there is a solo one then increment the lowest val
    // cout << "tot is " << tot << endl;


    for(int i = 0; i < N-onesEnd; i++) {
        // cout << "tot is " << tot << " " << i  << " is "  << multiply[i] << " sudo3s left " << sudoThrees << endl;
        if(sudoThrees && multiply[i] == 2) {
            tot = (tot * 3) % MOD;
            sudoThrees--;
        }
        else tot = (tot * multiply[i]) % MOD;
        // cout << "tot is " << tot << " but i  is " << multiply[i] << endl;

    }
    // cout << "tot is " << tot << endl;
    for(int i = 0; i < numTwos; i++) tot = (tot * 2) % MOD;
    // cout << "tot is " << tot << endl;
    for(int i = 0; i < numThrees; i++) tot = (tot * 3) % MOD;
    // cout << "tot is " << tot << endl;


    // edge case of all ones, set low to 1
    cout << max(low, (int)1) << endl << tot << endl;


    return 0;
}
// You need to just AC more (this is now free motivation)


/*
6
1 1 1 1 1 1

out:
1
9


7
2 2 2 1 1 1 1

Out:
6
36


13
5 2 1 1 1 1 1 1 1 1 1 1 1
-> 5 + 2
-> 5 * 3^3 * 2^2

*/