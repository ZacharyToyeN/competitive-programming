#include <stdio.h>
#include <stdlib.h>

// int main(void) {

//     int x = 23;
//     int * a = &x;

//     prinf("%d", *a);

//     return 0;
// }


struct monster {
   int hitpoints;
   int damage;
   char name[16];
};


void describeMonster(struct monster * input) {
    printf("monster name: %s \n",(*input).name);
    printf("monster HP: %d\n", (*input).hitpoints);
    printf("monster damage: %d\n", (*input).damage);
}

struct monster * createDracula(int hp, int damage) {

    // dynamic memory allocation:

    struct monster * drake = malloc(sizeof(struct monster));

    drake->hitpoints = hp;
    drake->damage = damage;
    drake->name[0] = 'd';
    drake->name[1] = 'r';
    drake->name[2] = 'a';
    drake->name[3] = 'c';
    drake->name[4] = 'u';
    drake->name[5] = 'l';
    drake->name[6] = 'a';
    drake->name[7] = '\0';

    return drake;
}


int drinkHealthPotion(struct monster * input) {
//    (*input).hitpoints += 100;
        input->hitpoints += 100;
        return 0;
}



int main () {
    // 0102530
    int i = 23;
    // 0102534

    // 0102558
    char test = '3';

    struct monster * drake = createDracula(2, 40);
    describeMonster(drake);
    drinkHealthPotion(drake);
    describeMonster(drake);

    free(drake);

    return 0;
}

