// https://dmoj.ca/problem/ccc16j4
// c++ is hard
#include <bits/stdc++.h>
#include<cmath>
using namespace std;

int main() {
    string s, m, h; // predeclare variables
    cin >> s;
    // stringstream ?????
    stringstream ss(s); // spliting stings is pain
    getline(ss, h, ':'); // getting ouput from the stream?
    getline(ss, m, ':');
    int min = stoi(m); // convert type
    int hour = stoi(h);
    // Python though -> h, m = map(int, input().split(":"))
    int dist = 120; // let's say we go 20km/h not in traffic and 10km/h in traffic
    while (dist > 0) {
        // cout << "dist" << dist << "\ttime " << hour << ":" << min << endl;
        int rush_hour = 0; // 0 for false, 1 for true
        if ((hour >= 7 && hour < 10)  || (15 <= hour && hour < 19)) rush_hour = 1; // rush hour is (l - r]
        // cout << "Rush hour? " << rush_hour << endl;
        if (dist == 10) { // edge
            dist -= 10;
            if (rush_hour) min += 20;
            else min += 10;
        }
        // Main case
        else {
            if (rush_hour) dist -= 10;
            else dist -= 20;
            min += 20;
        }
        // Keep track of time
        if (min >= 60){
            hour += 1;
            min -= 60;
        }
        if (hour >= 24) hour -= 24;
    }
    // The leading 0 :(
    // math is hard, string length
    if ((trunc(log10(hour)) + 1) == 1 || hour == 0) cout << "0";

    cout << hour << ":" << min;
    if (min == 0) cout << "0";
    cout << endl;
    return 0;
}