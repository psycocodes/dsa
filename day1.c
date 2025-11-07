/* day1.c
   Create and Print a singly linked list.
   Compile: gcc day1.c -o day1
   Run: ./day1
*/
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node* createNode(int val) {
    Node *n = malloc(sizeof(Node));
    if (!n) { perror("malloc"); exit(EXIT_FAILURE); }
    n->data = val;
    n->next = NULL;
    return n;
}

Node* append(Node *head, int val) {
    Node *n = createNode(val);
    if (!head) return n;
    Node *p = head;
    while (p->next) p = p->next;
    p->next = n;
    return head;
}

void printList(Node *head) {
    if (!head) { printf("List is empty.\n"); return; }
    Node *p = head;
    while (p) {
        printf("%d", p->data);
        if (p->next) printf(" -> ");
        p = p->next;
    }
    printf("\n");
}

void freeList(Node *head) {
    Node *t;
    while (head) { t = head; head = head->next; free(t); }
}

int main() {
    Node *head = NULL;
    int n, val;
    printf("How many nodes to create? ");
    if (scanf("%d", &n) != 1 || n < 0) return 0;
    for (int i = 0; i < n; ++i) {
        printf("Enter value for node %d: ", i+1);
        if (scanf("%d", &val) != 1) { i--; continue; }
        head = append(head, val);
    }
    printf("Created linked list:\n");
    printList(head);
    freeList(head);
    return 0;
}
