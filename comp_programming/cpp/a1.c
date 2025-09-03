// https://dmoj.ca/problem/a1
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
int main(){
    int num_strings;
    scanf("%d", &num_strings);
    for (int i = 0; i < num_strings; i++){
        printf("%d",i);
        char *string;
        char *line;
        char *temp;
        scanf("%s", &line);
        printf("%s" ,line);
        strncpy(temp, line, 1);
        printf("%s" ,line);
        int num = atoi(temp);
        free(temp);
        printf("%s",temp);
        strcpy(string, &line[2]);
        strcpy(&string[num], &string[num + 1]);
        printf("%s",string); 
        free(string);
    }
}