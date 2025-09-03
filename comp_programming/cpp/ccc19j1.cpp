#include <bits/stdc++.h>
// getting input in cpp looks scary in some problems
using namespace std;

int main() {
    int temp;
    int a = 0;
    int b = 0;
    for (int i = 0; i < 3; i++){
        cin >> temp;
        a += temp;
    }
    for (int i = 0; i < 3; i++){
        cin >> temp;
        b += temp;
    }
    if (a > b) printf("A\n"); // printf is faster I've been told
    else if (b > a) printf("B\n");
    else printf("T\n");

    return 0;
}
