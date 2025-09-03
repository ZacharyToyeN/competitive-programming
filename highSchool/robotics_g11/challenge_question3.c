#include <stdio.h>

int equal(int x, int y) {
    return ((x ^ y) | (x ^ y)>>1 | ((x ^ y)>>2) | ((x ^ y)>>3)  | ((x ^ y)>>4)  | ((x ^ y)>>5)  | ((x ^ y)>>6)  | ((x ^ y)>>7)  | ((x ^ y)>>8)  | ((x ^ y)>>9)  | ((x ^ y)>>10) | ((x ^ y)>>11) | ((x ^ y)>>12)) & 1;
}

int main()
{
    for (int i = 0; i <= 4096; i++)
    {
        for (int j = i; j <= 4096; j++)
        {
            int case = equal(i, j);
            if (i == j && case != 0)
            {
                printf("Wrong equals: \t %d %d", i, j);
            }
            if (i != j && case != 1)
            {
                printf("Wrong difference: \t %d %d", i, j);
            }
        }
    }
    printf("AC x8386560");

    return 0;
}