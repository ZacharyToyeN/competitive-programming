// https://dmoj.ca/problem/ccc19s3
// attempt 30min, get as many points as possible
// 9:32pm

// this looks really hard for some cases. . . wonder if recusion is the way to do this


// X X c
// X b X
// a X X
// where a b and c are numbers

// if there are 1 or 2 non-X squares its easy

// X X X
// X X b
// X a X 

#include <bits/stdc++.h>

using namespace std;
const int INF = 0x3f3f3f3f;

int square[4][4];

// if there are 2 filled squares in a row then the last square can be filled
int findTwo(int row, int col) {
    if(row == -1) {
        int filled = 0, unfilled = 0;
        for(int i = 0; i < 3; i++) {
            if(square[i][col] != INF) filled++;
            else unfilled = i;
        }
        if(filled != 2) return filled;
        if(unfilled == 0) square[0][col] = 2*square[1][col] - square[2][col];
        if(unfilled == 1) square[1][col] = square[0][col] + (square[2][col] - square[0][col]) / 2;
        if(unfilled == 2) square[2][col] = 2*square[1][col] - square[0][col];
    }
    else {
        int filled = 0, unfilled = 0;
        for(int i = 0; i < 3; i++) {
            if(square[row][i] != INF) filled++;
            else unfilled = i;
        }
        if(filled != 2) return filled;
        if(unfilled == 0) square[row][0] = 2*square[row][1] - square[row][2];
        if(unfilled == 1) square[row][1] = square[row][0] + (square[row][2] - square[row][0]) / 2;
        if(unfilled == 2) square[row][2] = 2*square[row][1] - square[row][0];
    }
    return INF;

}


int main() {
    cin.sync_with_stdio(0);
    cin.tie(0);
    for(int i = 0; i < 3; i++) {
        int j = 0;
        string ipt, temp;
        getline(cin, ipt);
        stringstream ss(ipt);
        while (getline(ss, temp, ' ')) {
            // cout << "Here " << i << ", " << j << " gets " << temp << endl;
            if(temp == "X") square[i][j] = INF;
            else square[i][j] = stoi(temp);
            j++;
        }
    }

    for(int i = 0; i < 3; i++) {
        findTwo(i,-1);
        findTwo(-1,i);
    }


    for(int i = 0; i < 3; i++) {
        for(int j = 0; j < 3; j++) {
            cout << square[i][j];
            if(j != 2) cout << " ";
        }
        cout << endl;
    }

    return 0;
}
// You need to just AC more