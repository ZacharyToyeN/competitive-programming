//https://dmoj.ca/problem/ccc18s2
// I need to get faster at solves

// probably a math way to do this instead of brute force
// formatting
#include <bits/stdc++.h>

using namespace std;
const int MN =100+3;

int flower[MN][MN];

int main() {
    int N;
    cin >> N;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            cin >> flower[i][j];
        }
    }

    // check no rotation
    bool noRot = true;
    for(int i = 1; i < N; i++) {
        for(int j = 0; j < N; j++) {
            if(flower[i-1][j] >= flower[i][j]) noRot = false;
        }
    }
    for(int i = 0; i < N; i++) {
        for(int j = 1; j < N; j++) {
            if(flower[i][j-1] >= flower[i][j]) noRot = false;
        }
    }

    if(noRot) {
        for(int i = 0; i < N; i++) {
            for(int j = 0; j < N; j++) {
                cout << flower[i][j];
                if(j != N-1) cout << " ";
            }
            cout << endl;
        }
        return 0;
    }

    // check 90 degrees rotation
    noRot = true;
    for(int i = 1; i < N; i++) {
        for(int j = N - 1; j >= 0; j--) {
            if(flower[j][i-1] >= flower[j][i]) noRot = false;
        }
    }
    for(int i = 0; i < N; i++) {
        for(int j = N - 2; j >= 0; j--) {
            if(flower[j+1][i] >= flower[j][i]) noRot = false;
        }
    }

    if(noRot) {
        for(int i = 0; i < N; i++) {
            for(int j = N - 1; j >= 0; j--) {
                cout << flower[j][i];
                if(j != 0) cout << " ";
            }
            cout << endl;
        }
        return 0;
    }


    // check 180 deg rotation
    noRot = true;
    for(int i = N-2; i >= 0; i--) {
        for(int j = N-1; j >= 0; j--) {
            if(flower[i+1][j] >= flower[i][j]) noRot = false;
        }
    }
    for(int i = N-1; i >= 0; i--) {
        for(int j = N-2; j >= 0; j--) {
            if(flower[i][j+1] >= flower[i][j]) noRot = false;
        }
    }

    if(noRot) {
        for(int i = N-1; i >= 0; i--) {
            for(int j = N-1; j >= 0; j--) {
                cout << flower[i][j];
                if(j != 0) cout << " ";
            }
            cout << endl;
        }
        return 0;
    }



    // check rotate 270
    noRot = true;
    for(int i = N-2; i >= 0; i--) {
        for(int j = 0; j < N; j++) {
            if(flower[j][i+1] >= flower[j][i]) {
                noRot = false;
            }
        }
    }
    for(int i = N-1; i >= 0; i--) {
        for(int j = 1; j < N; j++) {
            if(flower[j-1][i] >= flower[j][i]) {
                noRot = false;
            }
        }
    }
    if(noRot) {
        for(int i = N-1; i >= 0; i--) {
            for(int j = 0; j < N; j++) {
                cout << flower[j][i];
                if(j != N-1) cout << " ";
            }
            cout << endl;
        }
        return 0;
    }

    return 0;
}
// You need to just AC more

/*
3
3 7 9
2 5 6
1 3 4

*/