// ccc20j1
#include <stdio.h>
// learning c
int main() {
    int s, m, l;
    scanf("%i", &s);
    scanf("%i", &m);
    scanf("%i", &l);
    if ((s + 2 * m + 3 * l) < 10){
        printf("sad");
    }
    else{
        printf("happy");
    }
    return 0;
}