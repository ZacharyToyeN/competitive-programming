// https://dmoj.ca/problem/ccc23s3

// My failures
// A mix of my old python code, and balint's explaination
// https://docs.google.com/presentation/d/1Md3g-FYDl8thTnwHBeMULZ4v-TnjpHjZotdg1H3zfE8/edit#slide=id.g20c83560ecf_0_16

// Continuning from a while back

// Can't hold the grid, must print
#include <bits/stdc++.h>
#define FOR(i, a, b) for(int i = (a); i < (b); i++) // stealing code from Balint
#define ms(a, x) memset(a, x, sizeof(a))

const int INF = 0x3f3f3f3f; // add without overflowing
using namespace std;

const int MN = 2e5 + 5;

char temp[MN];

int main() {
    cin.sync_with_stdio(0); cin.tie(0); // freedom from scanf
    int N, M, R, C;
    cin >> N >> M >> R >> C;
    memset(temp, 'a', sizeof(temp));
    if ((C > M || R > N) ) { //|| (C == M && R >= 0 || R == N && C >= 0) && (R != C && M == N)
        cout << "IMPOSSIBLE\n";
        return 0;
    }

    if(R == N && M == C) {
        // don't do anything
        for(int i = 0; i < N; i++) {
            for(int j = 0; j < M; j++) {
                cout << 'a';
            }
        cout << endl;
        }
    }

    // cases will be different for eve/odd
    else if(R == N) {
        // only using the top row to as a control
        // the parity of number of columns and columns palindromes must be the same
        if(M % 2 == 0 && C % 2 != 0) {
            cout << "IMPOSSIBLE\n";
            return 0;
        }
        if(M % 2 == 0) { // even
            int mid = M/2;
            for(int i = 0; i < (M-C + 1)/2; i++) {
                temp[mid-i-1] = 'b';
                temp[mid+i] = 'b';
            }
        }

        // if odd any number is possible from [0, M]
        if(M % 2 == 1) { // odd
            int mid = M/2;
            if(C % 2 == 0) temp[mid] = 'b';
            for(int i = 1; i < (M-C)/2+1; i++) {
                temp[mid-i] = 'b';
                temp[mid+i] = 'b';
            }
        }
        for(int i = 0; i < M; i++) cout << temp[i];
        cout << endl;
        for(int i = 1; i < N; i++) {
            for(int j = 0; j < M; j++) cout << 'a';
            cout << endl;
        }

    }
    else if(C == M) {
        // using the first col as a control
        if(N % 2 == 0 && R % 2 != 0) {
            cout << "IMPOSSIBLE\n";
            return 0;
        }
        if(N % 2 == 0) { // even
            int mid = N/2;
            for(int i = 0; i < (N-R+1)/2; i++) {
                temp[mid-i-1] = 'b';
                temp[mid+i] = 'b';
            }
        }
        // if odd anything is possible
        if(N % 2 == 1) { // odd
            int mid = N/2;
            if(R % 2 == 0) temp[mid] = 'b';
            for(int i = 1; i < (N-R)/2+1; i++) {
                temp[mid-i] = 'b';
                temp[mid+i] = 'b';
            }
        }
        for(int i = 0; i < N; i++) {
            for(int j = 0; j < M; j++) {
                if(j == 0) cout << temp[i];
                else cout << 'a';
            }
            cout << endl;
        }

    }
    else { // Main case, control using Nth and Mth row
        for(int i = 0; i < N; i++) {
            for(int j = 0; j < M; j++) {
                if(j == M-1 && i == N-1) cout << 'z';
                else if (j == M-1 && i >= R) cout << 'b';
                else if (i == N-1 && j >= C) cout << 'b';
                else cout << 'a';
            }
            cout << endl;
        }
    }

    return 0;
}