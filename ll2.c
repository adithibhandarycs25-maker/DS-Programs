

/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */

    

struct ListNode* removeElements(struct ListNode* head, int val) {
    
    struct ListNode *temp;

    // Remove matching nodes from the beginning
    while (head != NULL && head->val == val) {
        temp = head;
        head = head->next;
        free(temp);
    }

    // Remove matching nodes from the remaining list
    temp = head;

    while (temp != NULL && temp->next != NULL) {
        if (temp->next->val == val) {
            struct ListNode *del = temp->next;
            temp->next = del->next;
            free(del);
        }
        else {
            temp = temp->next;
        }
    }

    return head;
}
