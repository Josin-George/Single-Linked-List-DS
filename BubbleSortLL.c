//sorting of the nodes
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

struct Node* head = NULL;

struct Node* create_node(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void insert_end(int data) {
    struct Node* newNode = create_node(data);
    if (head == NULL) {
        head = newNode;
        return;
    }
    struct Node* temp = head;
    while (temp->next) temp = temp->next;
    temp->next = newNode;
}

void display() {
    struct Node* temp = head;
    while (temp) {
        printf(": %d ", temp->data);
        temp = temp->next;
    }
 //   printf("NULL\n");
}

void bubble_sort() {
    if (!head)
        return;

    int swapped = 1;
    struct Node *ptr;
    struct Node *last = NULL;

    while (swapped) {
        swapped = 0;
        ptr = head;

        while (ptr->next != last) {
            if (ptr->data > ptr->next->data) {
                int temp = ptr->data;
                ptr->data = ptr->next->data;
                ptr->next->data = temp;
                swapped = 1;
            }
            ptr = ptr->next;
        }
        last = ptr;
    }
}

int main() {
    int n, val;
    printf("Enter number of nodes: ");
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        printf("Enter %d th value : ",i);
        scanf("%d", &val);
        insert_end(val);
    }
    printf("\nBefore sorting: ");
    display();
    bubble_sort();
    printf("\nAfter sorting: ");
    display();
    return 0;
}
