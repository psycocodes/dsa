/* day4.c
   Menu-driven singly linked list operations:
   a) insert at index
   b) insert by value (after first occurrence)
   c) delete at index
   d) delete by value (first occurrence)
   e) print list
   f) search (first index)
   g) isEmpty
   Compile: gcc day4.c -o day4
   Run: ./day4
*/
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node* createNode(int val) {
    Node *n = malloc(sizeof(Node));
    if (!n) { perror("malloc"); exit(EXIT_FAILURE); }
    n->data = val; n->next = NULL;
    return n;
}

Node* insertAtIndex(Node *head, int idx, int val) {
    if (idx < 0) return head;
    Node *n = createNode(val);
    if (idx == 0) { n->next = head; return n; }
    Node *p = head;
    for (int i = 0; p && i < idx-1; ++i) p = p->next;
    if (!p) { // index out of bounds: append to end
        if (!head) return n;
        p = head; while (p->next) p = p->next;
        p->next = n;
    } else {
        n->next = p->next;
        p->next = n;
    }
    return head;
}

// insert after first occurrence of target; if not found append at end
Node* insertByValue(Node *head, int target, int val) {
    Node *n = createNode(val);
    if (!head) return n;
    Node *p = head;
    while (p && p->data != target) p = p->next;
    if (!p) { // append
        p = head; while (p->next) p = p->next;
        p->next = n;
    } else {
        n->next = p->next;
        p->next = n;
    }
    return head;
}

Node* deleteAtIndex(Node *head, int idx) {
    if (!head || idx < 0) return head;
    if (idx == 0) {
        Node *t = head; head = head->next; free(t); return head;
    }
    Node *p = head;
    for (int i = 0; p->next && i < idx-1; ++i) p = p->next;
    if (!p->next) return head; // out of bounds
    Node *t = p->next; p->next = t->next; free(t);
    return head;
}

Node* deleteByValue(Node *head, int val) {
    if (!head) return head;
    if (head->data == val) {
        Node *t = head; head = head->next; free(t); return head;
    }
    Node *p = head;
    while (p->next && p->next->data != val) p = p->next;
    if (p->next) { Node *t = p->next; p->next = t->next; free(t); }
    return head;
}

void printList(Node *head) {
    if (!head) { printf("List is empty.\n"); return; }
    Node *p = head;
    while (p) { printf("%d", p->data); if (p->next) printf(" -> "); p = p->next; }
    printf("\n");
}

int search(Node *head, int val) {
    int idx = 0;
    while (head) {
        if (head->data == val) return idx;
        head = head->next; idx++;
    }
    return -1;
}

bool isEmpty(Node *head) { return head == NULL; }

void freeList(Node *head) {
    Node *t;
    while (head) { t = head; head = head->next; free(t); }
}

int main() {
    Node *head = NULL;
    int choice, idx, val, target;
    while (1) {
        printf("\nMenu:\n1.insertAtIndex  2.insertByValue(after first)\n3.deleteAtIndex  4.deleteByValue(first)\n5.printList  6.search  7.isEmpty  8.exit\nChoose: ");
        if (scanf("%d", &choice) != 1) break;
        switch (choice) {
            case 1:
                printf("Index: "); scanf("%d", &idx);
                printf("Value: "); scanf("%d", &val);
                head = insertAtIndex(head, idx, val);
                break;
            case 2:
                printf("Target value (insert after if found): "); scanf("%d", &target);
                printf("Value to insert: "); scanf("%d", &val);
                head = insertByValue(head, target, val);
                break;
            case 3:
                printf("Index to delete: "); scanf("%d", &idx);
                head = deleteAtIndex(head, idx);
                break;
            case 4:
                printf("Value to delete (first occurrence): "); scanf("%d", &val);
                head = deleteByValue(head, val);
                break;
            case 5:
                printList(head);
                break;
            case 6:
                printf("Value to search: "); scanf("%d", &val);
                idx = search(head, val);
                if (idx >= 0) printf("Found at index %d\n", idx); else printf("Not found\n");
                break;
            case 7:
                printf(isEmpty(head) ? "Empty\n" : "Not empty\n");
                break;
            case 8:
                freeList(head);
                return 0;
            default:
                printf("Invalid choice\n");
        }
    }
    freeList(head);
    return 0;
}
