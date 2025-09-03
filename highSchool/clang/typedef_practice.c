#include <stdio.h>
#include <stdlib.h>


// struct soldier {
//     int damage;
//     int hp;
// };

// typedef struct soldier Soldier;

typedef struct soldier {
    int damage;
    int hp;
} Soldier;



void printSoldier(Soldier* a) {
    printf("health: %d ", a->hp);
    printf("damage: %d\n", a->damage);
}


Soldier * createSoldier(int health, int damage) {
    Soldier *b;
    b = malloc(sizeof(Soldier));
    b->damage = damage;
    b->hp = health ;
    return b;
}

int main(void) {
    printf("hello");

    Soldier * b = createSoldier(20, 500);
    printSoldier(b);

    free(b);
    return 0;
}