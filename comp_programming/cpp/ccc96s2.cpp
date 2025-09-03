// https://dmoj.ca/problem/ccc96s2
// I'm so bad

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 16 + 2;
const int MOD = 1e9 + 7;

int num[55];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N;
    cin >> N;
    string number;
    for(int n = 0; n < N; n++) {
        if(n) cout << endl;
        memset(num, 0, sizeof(num));
        cin >> number;
        for(int i = 0; i < (int)number.length(); i++) num[i] = number[i]-'0';
        int e = number.length() - 1; // start and end pointers

        cout << number << endl;

        bool fail = true;
        for(int i = 0; i < (int)number.length()-2; i++) {
            e--;
            num[e] -= num[number.length()-1-i];

            int carry = 1, place = e-1;
            if(num[e] < 0) {
                num[e] += 10;
                while(carry) {
                    if(place == -1) fail = true;
                    num[place] -= carry;
                    if(num[place] < 0) num[place] += 10;
                    else break;
                    place--;
                }
            }
            bool printing = false;
            if(e) {
                for(int j = 0; j <= e; j++) {
                    if(num[j] || printing) {
                        if(j == e && !printing) break;
                        cout << num[j];
                        printing = true;
                    }
                }
                if(printing) cout << endl;
            }

            if(i == (int)number.length()-3 && num[0] == 1 && num[1] == 1) fail = false;
        }
        if(fail) cout << "The number " << number << " is not divisible by 11.";
        else cout << "The number " << number << " is divisible by 11.";

        cout << endl;
    }

    return 0;
}
// You need to just AC more

/*
1
123456789

3
2760826755553555739847427763754342193626777697808
123456789
123456795

*/