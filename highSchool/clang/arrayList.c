#include <stdio.h>
#include <stdlib.h>

// TODO: Fix problems
//



// The 'class'
typedef struct arrayList {
    int size;
    int capacity;
    int *data; // dynamically allocated array
} ArrayList;


ArrayList * createEmptyArrayList() {
    ArrayList * new_list = malloc(sizeof(ArrayList));
    new_list->size = 0;
    new_list->capacity = 1;
    new_list->data = malloc(sizeof(int) * new_list->capacity);

    return new_list;
}

int getArrayListLength(ArrayList * list) {
    if (list == NULL){ // Safety
        return 0;
    }
    return list->size;
}

// TODO: Documentation
// RETURN | -1 means that the list was NULL. 0 means success
int listPushBack (ArrayList * list, int value) {
    // printf("Push Back: %d\n", value); // Debug
    if (list == NULL) {
        return -1;
    }
    if (list->capacity == list->size ) {
        // double size, keep it int
        int *new_list = malloc(sizeof(int) * (list->capacity * 2)); // oH bUt bIt mAnIpUlAtiOn tO maKe It sLiGHtLy oPtImIzEd | list->capacity << 1
        // copy list
        for (int i = 0; i <= list->size; i++) {
            new_list[i] = list->data[i];
        }
        // Free the old list, and set the new list
        free(list->data); // Maybe I can't?
        list->data = new_list;
        list->capacity *= 2; // Capacity is now twice as big so it's amortized O(1) with a worst case of O(N)
        // printf("Doubled %d, size %i ",list->capacity); // Debug
    }

    list->data[list->size] = value; // set the value
    list->size ++;    // Increase size of list
    // printf("added %d, current size %d\n", list->data[list->size], list->size); // Debug
    return 0;
}

// Finds the first instance of a number, and stores it at the result variable
// Return of -1 means that the list is NULL. 0 is success.
int findIndexOf( ArrayList * list, int targetValue, int result) {
    // do a linear search
    if (list == NULL) return -1;
    for(int cnt = 0; cnt <= list->size; cnt++) {
        if (list->data[cnt] == targetValue) {
        result = cnt; // Return the index to the result variable
        return 0;
        }

    }
    result = -1;    // Not in array
    return 0;

    // DO THE REST
}

// write a function to get element at index x in constant time:
// the return is reserved only for any error states
// a return of 0 means success
// -1 means list was null
// 1 means list size was too small (index was out of range)
// 2 means index was invalid due to being negative....
int getElement (ArrayList * list, int index, int * result) {
    if (list == NULL){ // Safety
        return -1;
    }
    if (list->size <= index) {
        return 1;
    }
    if (index < 0) {
        return 2;
    }
    *result = list ->data[index];
    return 0;
}

// TODO: this isn't ideal
// 1 if there is no list or the len is 0
int listPopBack (ArrayList * list, int* result ) {
    printf("works");
    if (list == NULL) return 1;

    // if (list->capacity == 0) return 1;
    if (list->size == 0) return 1;

    //what should we do here?
    list->size = list->size -1;

    *result = list->data[list->size + 1];
    return 0;
}

int popBack (ArrayList * list) {
    if (list == NULL) return -1;
    if (list->size == 0) return 1;
    list->size --;
    return 0;
}

int freeList (ArrayList * list ) {
    if (list == NULL) {
        return -1;
    }
    free(list->data);
    free(list);
    return 0;
}

// Return | -1 means list is NULL, 1 means failed to get an element
int printList(ArrayList * list ) {
    if (list == NULL) return -1;
    printf("[");
    for (int i = 0; i < getArrayListLength(list); i++) {
        int result;
        int errorStatus = getElement(list, i, &result);
        if (errorStatus != 0){
            printf("\n===================\nFailure To Get Element!\n===================\n");
            return 1;
        }
        if (i == getArrayListLength(list) - 1) printf("%d", result);
        else printf("%d, ", result);
    }
    printf("]\n");

    // printf("Returning. . .\n");
    return 0;
}

// Updates a index of the array
// So this is why preallocating memory is faster slightly in python
int updateIndex(ArrayList * list, int index, int value){
    if (list == NULL) return -1;
    if (index >= list->size || index < 0) return 1;
    list->data[index] = value;
    return 0;
}

int deleteIndex(ArrayList * list, int index) {
    if (list == NULL) return -1;
    if (index >= list->size || index < 0) return 1;

    for (int i = index; i < list->size -1; i++) { // Shift everything past the index, 1 to the left
        list->data[i] = list->data[i + 1];
    }
    list->size--;
    return 0;
}

int pushIndex(ArrayList * list, int index, int value) {
    if (list == NULL) return -1;
    if (index > list->size || index < 0) return 1;
    if (list->capacity == list->size ) {
        int *new_list = malloc(sizeof(int) * (list->capacity * 2)); // oH bUt bIt mAnIpUlAtiOn tO maKe It sLiGHtLy oPtImIzEd | list->capacity << 1
        // copy list
        for (int i = 0; i < index; i++) {
            new_list[i] = list->data[i];
        }
        new_list[index] = value;
        for (int i = index + 1; i < list->size; i++) {
            new_list[i] = list->data[i];
        }
        free(list->data); // Maybe I can't?
        list->data = new_list;
        list->capacity *= 2; // Capacity is now twice as big so it's amortized O(1) with a worst case of O(N)
        // printf("Doubled %d, size %i ",list->capacity); // Debug
    }
    else { // no need to reallocate memory
        for (int i = list->size -2; i >= index; i--){
            list->data[i + 1] = list->data[i]; // backwards
        }
        list->data[index] = value;
    }
    list->size ++;
    return 0;
}


int main() {
    // keep asking the user to enter a number as many times as necessary
    // they can send an EOF signal to indicate that is the end of the input

    // at the end. sort all of their numbers and print them in the sorted order

    // create an empty list:
    printf("Running\n");
    ArrayList * tmp = createEmptyArrayList();

    for(int i = 0; i <= 5; i++) {
        int errorFlag = listPushBack(tmp, 10 * i+235);
        if (errorFlag != 0) {
            printf("error: failed pushing back to the list\n");
            freeList(tmp);
            return 1;
        }
        // for (int i = 0; i < getArrayListLength(tmp); i++) printf("Print: %i\n",tmp->data[i]); // DEBUG statement

    }
    // printf("%i",getArrayListLength(tmp));

    int *nope;
    int error;
    printf("Starting...\n");
    error = printList(tmp);
    // printf("%d\n",error);
    printf("Test pop back\n");
    popBack(tmp);
    // int fl = listPopBack(tmp, nope); // Seg faults (core dumped)
    printList(tmp);
    updateIndex(tmp, 0, 1);
    printList(tmp);
    listPushBack(tmp, 31415);
    printList(tmp);
    deleteIndex(tmp, 3);
    printList(tmp);
    pushIndex(tmp, 1, 435453);
    printList(tmp);



    freeList(tmp); // No memory leaks

}