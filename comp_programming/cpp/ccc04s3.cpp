// 2:06
// no template gotta learn to write the stuff out
// https://dmoj.ca/problem/ccc04s3
#include <iostream>
#include <cctype>
#include <string>
#include <vector>
using namespace std;
#define pb(x) push_back(x)

const int INF = 0x3f3f3f3f;

bool defed[10][9];
string sheet[10+1][9+1];
int numsheet[10+1][9+1];
vector<pair<int, int>> added[10][9];

int follow(int x, int y, vector<pair<int, int>> vis) {
    // cout << "x: " << x << " y: " << y << endl;
    if(defed[x][y]) return numsheet[x][y]; // if defined
    for(auto square: vis) {
        if(square == make_pair(x, y)) {
            defed[x][y] = true; // loop, defined as null
            return -INF; // null
        }
    }
    // cout << "Passed 1" << endl;
    int total = 0, answer = 0;
    vis.push_back({x, y});
    for(auto [x1, y1]: added[x][y]) { // all connections
        // cout << "Connected to " << x1 << " " << y1 << endl;
        if(x == x1 && y == y1) { // self reference
            defed[x][y] = true; // defined as null
            return -INF;
        }
        answer = follow(x1, y1, vis); // recursion
        if(answer == -INF) { // null
            defed[x][y] = true;
            return -INF;
        }
        total += answer;
    }
    // cout << "total is  " << total << endl;
    numsheet[x][y] = total;
    defed[x][y] = true;
    return total;
}

int main () {
    int N = 10, M = 9;
    for(int i = 0; i < N; i++) {
        for(int j=0; j < M; j++) {
            cin >> sheet[i][j];
            numsheet[i][j] = -INF;
        }
    }
    for(int i = 0; i < N; i++) {
        for(int j=0; j < M; j++) {
            if(isdigit(sheet[i][j][0])) {
                defed[i][j] = true;
                numsheet[i][j] = stoi(sheet[i][j]);
            }
        }
    }


    for(int i = 0; i < N; i++) {
        for(int j=0; j < M; j++) {
            if(!defed[i][j]) {
                while(sheet[i][j].find("+") < 100000) { // VERY sketchy/ scuffed
                    // cout << sheet[i][j].find("+") << endl;
                    string partial = sheet[i][j].substr(0, sheet[i][j].find("+"));
                    int x = (int)(partial.at(0) -'A');
                    // cout << partial.substr(1,partial.length()-1) << endl;
                    // cout << sheet[i][j].length() << endl;
                    int y = stoi(partial.substr(1,partial.length()-1))-1;
                    // int y = 0;

                    added[i][j].push_back({x,y});
                    sheet[i][j].erase(0,sheet[i][j].find("+") + 1);
                }
                string partial = sheet[i][j].substr(0, sheet[i][j].find("+"));
                int x = (int)(partial.at(0) -'A');
                // cout << partial.substr(1,partial.length()-1) << endl;
                // cout << sheet[i][j].length() << endl;
                int y = stoi(partial.substr(1,partial.length()-1))-1;
                // int y = 0;

                added[i][j].push_back({x,y});
            }
        }
    }
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            vector<pair<int, int>> temp;
            if(!defed[i][j]) {
                if(follow(i, j, temp) == -INF) numsheet[i][j] = -INF;
            }
        }
    }

    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            // for(auto [x,y]:added[i][j]) cout << "i: " << i << " j: " << j << " has " << x << " " << y << endl;
            if(numsheet[i][j] != -INF)cout << numsheet[i][j];
            else cout << "*";
            if(j != M-1) cout << " ";
        }
        cout << endl;
    }


    // for(int i = 0; i < N; i++) {
    //     for(int j = 0; j < M; j++) {
    //         for(auto [x,y]:added[i][j]) cout << "i: " << i << " j: " << j << " has " << x << " " << y << endl;
    //     }
    // }

    return 0;
}
/*
1 2 3 A1+A2+A3 A3+A4 A1+A4+A5 A8+A9 A9 A8
0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0

*/