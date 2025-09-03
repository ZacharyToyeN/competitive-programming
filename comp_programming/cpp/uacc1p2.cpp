// https://dmoj.ca/problem/uacc1p2

#include <bits/stdc++.h>

using namespace std;
// just math

int main() {
    int N;
    cin >> N;
    if (N == 2) {
        cout << 1 << endl;
        return 0;
    }
    // plant n / 2 trees
    if(N % 2 == 0) {
        if((N - 2) % 4 == 0) cout << N*2 - N / 2 - 2 << endl;
        else cout << N*2 - N / 2 - 1 << endl;
    }
    else {
        if((N-1) % 4 == 0) cout << 2*N - N / 2 - 2 << endl;
        else cout << 2*N - N / 2 - 1 << endl;
    }


    return 0;
}


// 4 | 5
//SXOE
//OOOX

// 6 | 7
//SXOOOE
//OOOXOO

// 8 | 11
//SXOOOXOE
//OOOXOOOX

// 10 | 13
//SXOOOXOOOE
//OOOXOOOXOO

// 12 | 17
//SXOOOXOOOXOE
//OOOXOOOXOOOX





// 3 | 4
//SXE
//OOO

// 5 | 6
//SXOOE
//OOOXO

// 7 | 8
//SXOOOXE
//OOOXOOO

// 9 | 12
//SXOOOXOOE
//OOOXOOOXO

// 11 | 16
//SXOOOXOOOXE
//OOOXOOOXOOO