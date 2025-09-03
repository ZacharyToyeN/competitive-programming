// https://dmoj.ca/problem/cco02p6

// Observations: Optimal to end on 0 fuel, therefore just work backwards (dont refuel, or refuel each time)
// State: dp[i][j] -> Finish i laps, holding enough fuel to do j laps.


#include <bits/stdc++.h>
#define ll long long
#define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 105 ;
const int MOD = 1e9 + 7;

int dp[MN][MN], trace[MN][MN];
// total fuel needed for i laps consecutively, fuel[i] = amount of fuel to add
int totFuel[MN], tank[MN];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int laps, baseLap, incLapPerL, baseLPL, incLPL, baseStopTime, incStopTimePerL;// LPL = laps per litre
    // baseLap time can be ignored (add laps*baseLap time in the end)

    while(true) {
        cin >> laps >> baseLap >> incLapPerL >> baseLPL >> incLPL >> baseStopTime >> incStopTimePerL;
        for(int i = 0; i < laps; i++) {

        }


        dp[0][0] = 0;
        for(int i = 1; i < laps; i++) { // take a pit stop after ever lap, end each lap with 0 fuel
            dp[0][i] = dp[0][i-1] + baseStopTime + (incLapPerL + incStopTimePerL) * (baseLPL / (1-incLPL));
        }
        for(int i = 1; i < laps; i++) {
            for(int j = 0; j < laps; j++) {
                dp[i][j] = 0;
                dp[i][j] = dp[i][j-1] + baseStopTime + (incLapPerL + incStopTimePerL) * ((baseLPL + incLPL*fuel held) / (1-incLPL)); // stop
                int other = dp[i-1][j-1] + (incLapPerL) * ((baseLPL + incLPL*tank[j]) / (1-incLPL)); // don't stop
            } 
        }
    }


    return 0;
}
// You need to just AC more

/*
3 100 0 10 0 20 0
3 100 0 10 .1 20 0
3 100 2 10 0 20 1
3 100 4 10 0 20 1
3 100 2 10 .1 20 1

*/

// how much fuel to load for 1 tank
// fuel used = fuel con + (fuel con increase per L * fuel used)
// x = a + bx
// 0 = a + bx - x
// -a/(b-1) = x
// a / (1-b) = x
// add time equal to (incLapPerL + incStopTimePerL) * (baseLPL / (1-incLPL))

// how much fuel to load wi (with c fuel you can do x laps)
// fuel used = fuel con + fuel con increase per L(fuel used + c)
// x = a + b(x + c)
// -a = bx - x + bc
// -(a+bc) = x(b-1)
// -(a+bc)/(b-1)
// (a+bc)/(1-b)
// add time equal to (incLapPerL + incStopTimePerL) * ((baseLPL + incLPL*fuel held) / (1-incLPL))