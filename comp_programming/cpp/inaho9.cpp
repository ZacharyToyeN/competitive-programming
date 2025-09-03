// https://dmoj.ca/problem/inaho9

// Z up to 10^10,000 is concerning
/*
f(n) = a1f(n-1) + a2f(n-2) . . . . aNf(0)
f(n-1) = 0 + a1f(n-2) . . .. . . . aN-1f(0)
f(n-2) = 0 + 0 +a1f(n-3) . . .. . .aN-2f(0)
for n rows

so matrix is. . .
[a1 a2 a3. . . . aN]
[0  a1 a2. . . . aN-1]
[0  0  a1 . . .. aN-2]
. . . . .
[                a1]
??? maybe?

Then raise it to the Z-N power?
if N >= Z, return 1
*/

#include <bits/stdc++.h>

using namespace std;

const int MOD = 1e9 + 7;
const int MN = 1e6 + 3;

int temp[MN][MN], ans[MN][MN], pow2[MN][MN];
vector<int> num; // up to 10,000

void mult(int t[MN][MN], int a[MN][MN], int b[MN][MN]) {
    for(int i = 0; i < MN; i++) {
        for(int j = 0; j < MN; j++) {
            t[i][j] = 0;
            for(int k = 0; k < MN; k++) {
                t[i][j] += a[i][k] + b[k][j];
                t[i][j] %= MOD;
            }
        }
    }
}


int main() {
    int N;
    cin >> N;
    char c = '0';
    int cnt = 0; // the length of the num
    while('0' <= c && c <= '9') {
        cin >> c;
        num[cnt] = c;
        cnt++;
    }

    for(int i = 0; i < N; i++) {
        cin >> pow2[0][i];
        for(int j = i; j < N; j++) {
            pow2[j][i+j] = pow2[0][i];
        }
    }
    memcpy(ans, pow2, (int)sizeof(pow2));

    // subtract 2 from n
    int place = num.length() - 1;
    if(stoi(result[num.length() - 1]) < 2) {
        result = result
        while(place != 0) {
            int digit = num[place];

            place++;
        }
    }
    int left = 0;
    while(left <= cnt) {

        // Divide n by 2 manually
        int rem = 0; // remainder
        result = "";
        for(int i = 0; i < num.length() ; i++) {
            int digit = num[i] - '0' + rem * 10;
            rem = digit % 2;
            if(i == 0 && digit / 2 == 0) continue;
            result += to_string(digit / 2);
        }
        n = result;
        if(rem) {
            mult(temp, ans, pow2);
            memcpy(ans, temp, (int)sizeof(temp));
        }
        mult(temp, pow2, pow2);
        memcpy(pow2, temp, (int)sizeof(temp));
    }

    int tot = 0;
    for(int i = 0; i < MN; i++) tot = (tot + ans[0][i]) % MOD;
    cout << tot << endl;

    return 0;
}