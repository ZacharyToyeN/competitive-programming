#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    int tile;
    char numbers;
    char* parts;
    scanf("%s", &numbers);
    printf("%s", numbers);
    parts = strtok (numbers, " ");
    
    while (parts != NULL) {
        printf ("%s\n", parts);
        parts = strtok (NULL, " ");
    }

    int x = atoi(numbers[0]);
    int y = atoi(numbers[2]);
    scanf("%d", &tile);
    printf("%d", x/tile * y/tile);
    return 0;
}