#include <stdio.h>
#include <stdlib.h>
// Node class
// ./a.out
// segmenttation fault . . . .


struct Node {
    int value;
    struct Node* next;
};
// Function for creating a node
struct Node * create_node(int val) {
    struct Node * new_node = malloc(sizeof(struct Node));
    if (new_node == NULL) return NULL;
    new_node->next = NULL;
    new_node->value = val;
    return new_node;
}


// insert node
// return 0 on success 1 on failure
int prepend(struct Node** head, int val) {
    struct Node* new_node = create_node(val);
    if (new_node == NULL){
        return 1;
    }
    new_node->next = *head; // Set the point to the object it self instead of it's pointer
    *head = new_node;
    return 0;
}



// Function to print the list
void print_list(struct Node* head) {
    // Iterate through the list and print the data of each node
    struct Node* current = head;
    while (current != NULL) {
        printf("%i\n", current->value); // why ls?
        current = current->next;
    }
}

void free_list(struct Node* head) {
    // struct Node* temp = head;
    // while (head != NULL) {
    //     temp = head->next;
    //     free(head);
    //     head = temp;
    // }

    if (head != NULL) {
        free_list(head->next);
        free(head);
    }
}



int main() {
    struct Node * linkedlist = create_node(3);
    if (linkedlist == NULL) return 0;

    for (int i = 0; i <= 10; i++) {
        // if the function fails to prepend, it will
        // return the same pointer as before
        int result = prepend(&linkedlist, i + 10);
        if (result == 1) break;
    }

    print_list(linkedlist);
    free_list(linkedlist);

    return 0;
}