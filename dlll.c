
#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *prev, *next;
};

struct node* create(int x) {
    struct node *newnode = malloc(sizeof(struct node));
    newnode->data = x;
    newnode->prev = NULL;
    newnode->next = NULL;
    return newnode;
}

void insert(struct node **head, int x) {
    struct node *newnode = create(x);
    if (*head == NULL) {
        *head = newnode;
        return;
    }

    struct node *temp = *head;
    while (temp->next != NULL)
        temp = temp->next;

    temp->next = newnode;
    newnode->prev = temp;
}

int isSorted(struct node *head) {
    while (head && head->next) {
        if (head->data > head->next->data)
            return 0;
        head = head->next;
    }
    return 1;
}

int minimumPairRemoval(struct node **head) {
    int count = 0;

    while (!isSorted(*head)) {
        struct node *temp = *head;
        struct node *minnode = temp;
        int minsum = temp->data + temp->next->data;

        while (temp->next != NULL) {
            int sum = temp->data + temp->next->data;

            if (sum < minsum) {
                minsum = sum;
                minnode = temp;
            }
            temp = temp->next;
        }

        struct node *del = minnode->next;

        minnode->data = minsum;
        minnode->next = del->next;

        if (del->next != NULL)
            del->next->prev = minnode;

        free(del);
        count++;
    }

    return count;
}

int main() {
    struct node *head = NULL;
    int n, x;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter array elements: ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &x);
        insert(&head, x);
    }

    int ans = minimumPairRemoval(&head);

    printf("Minimum operations: %d\n", ans);

    printf("Final list: ");
    while (head != NULL) {
        printf("%d ", head->data);
        head = head->next;
    }

    return 0;
}
