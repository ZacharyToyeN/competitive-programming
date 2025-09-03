// https://dmoj.ca/problem/bts17p3
// interger overflow. . .
// double?
#include <bits/stdc++.h> // all in one library so I'm told
using namespace std;

int main() {
    double total = 0, low = 0, high = 0; 
    int N = 0, temp = 0;
    scanf("%d", &N); // scanf stops reading after any whitespace? also faster for some reason
    for (int i = 0; i < N; i++){
        scanf("%d", &temp);
        total += temp;
    }
    if (N == 1){
        printf("%d\n%d\n", int(total), int(total));
        return 0; // I like this exit() but I can use it
    }

    high = total + 0.5 * N;
    low =  total - 0.5 * N;
    if (fmod(floor(low), 2) == 0) printf("%.0lf\n", floor(low)); // floor it
    else printf("%.0lf\n", round(low)); // round always goes up

    if (fmod(floor(high), 2) == 0) printf("%.0lf\n", floor(high)); // floor it
    else printf("%.0lf\n", round(high)); // round always goes up

    return 0;
}