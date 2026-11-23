
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *prev;
    struct Node *next;
};

// Create a new node
struct Node* createNode(int value) {
    struct Node *newNode;

    newNode = (struct Node*)malloc(sizeof(struct Node));

    newNode->data = value;
    newNode->prev = NULL;
    newNode->next = NULL;

    return newNode;
}

// Create DLL by inserting at end
struct Node* createList(struct Node *head, int value) {
    struct Node *newNode = createNode(value);
    struct Node *temp;

    if (head == NULL)
        return newNode;

    temp = head;

    while (temp->next != NULL) {
        temp = temp->next;
    }

    temp->next = newNode;
    newNode->prev = temp;

    return head;
}

// Insert a node to the left of a given value
struct Node* insertLeft(struct Node *head,
                        int key, int value) {
    struct Node *temp = head;
    struct Node *newNode;

    while (temp != NULL && temp->data != key) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Node not found\n");
        return head;
    }

    newNode = createNode(value);

    newNode->next = temp;
    newNode->prev = temp->prev;

    if (temp->prev != NULL) {
        temp->prev->next = newNode;
    }
    else {
        head = newNode;
    }

    temp->prev = newNode;

    return head;
}

// Delete node based on a specific value
struct Node* deleteNode(struct Node *head, int key) {
    struct Node *temp = head;

    while (temp != NULL && temp->data != key) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Node not found\n");
        return head;
    }

    if (temp->prev != NULL) {
        temp->prev->next = temp->next;
    }
    else {
        head = temp->next;
    }

    if (temp->next != NULL) {
        temp->next->prev = temp->prev;
    }

    free(temp);

    return head;
}

// Display DLL
void display(struct Node *head) {
    struct Node *temp = head;

    if (head == NULL) {
        printf("List is empty\n");
        return;
    }

    while (temp != NULL) {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    }

    printf("NULL\n");
}

int main() {
    struct Node *head = NULL;
    int n, value, key, i;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter value: ");
        scanf("%d", &value);
        head = createList(head, value);
    }

    printf("\nOriginal Doubly Linked List:\n");
    display(head);

    printf("\nEnter the value before which to insert: ");
    scanf("%d", &key);

    printf("Enter new value: ");
    scanf("%d", &value);

    head = insertLeft(head, key, value);

    printf("\nAfter insertion:\n");
    display(head);

    printf("\nEnter value to delete: ");
    scanf("%d", &key);

    head = deleteNode(head, key);

    printf("\nAfter deletion:\n");
    display(head);

    return 0;
}
