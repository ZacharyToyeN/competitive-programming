// https://dmoj.ca/problem/dmopc15c4p3
// Ohhhh I'm stupid

// fixing old wrong answers hopefully
// old solution went left to right, not going over all possibilities
#include <bits/stdc++.h>
#include <numeric>
using namespace std;
const int INF = 0x3f3f3f3f;

int atks[8];
int main () {
    cin.sync_with_stdio(0); cin.tie(0); // freedom from scanf
    int G;
    cin >> G;
    for (int i = 0; i < G; i++) {
        int N, H, TH, md = 0, tpd = 0, cpd = 0; // H = health, TH = taunt health
        cin >> N;
        for (int j = 0; j < N; j++) {
            cin >> atks[j];
        }
        cin >> H >> TH;
        // input setup done
        for (int j = 0; j < N; j++) tpd += atks[j]; // where is my sum() function
        for (int j = 0; j <= N; j++) { // j - k = damage dealt to minion, outside is player damage
            md = atks[j];
            cpd = tpd - md;
            for (int k = j+1; k < N; k++) {
                cout << "comparing cpd " << cpd << " md: "<< md << "\n";
                if (md >= TH) {
                    if (cpd >= H) {
                        cout << "LETHAL\n";
                        goto done;
                    }
                    break;
                }
            md += atks[k];
            cpd -= atks[k];
            }
        }
        cout << "NON LETHAL\n";
    done:
        continue;
    }
    return 0;
}


/*
[3, 8, 3]
3
8
3
38
33
83
383
for (int i = len of list; i > 1; i--) {
    for (int j = 0; j > len of list;)
}
2^n+1

*/