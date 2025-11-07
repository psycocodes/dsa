/* day5.c
   a) Search by value and print index of each occurrence
   b) Reverse linked list (iterative)
   c) Delete all occurrences of a value
   Compile: gcc day5.c -o day5
   Run: ./day5
*/
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node* createNode(int v) {
    Node *n = malloc(sizeof(Node));
    if (!n) { perror("malloc"); exit(EXIT_FAILURE); }
    n->data = v; n->next = NULL; return n;
}

Node* append(Node *head, int v) {
    Node *n = createNode(v);
    if (!head) return n;
    Node *p = head; while (p->next) p = p->next; p->next = n; return head;
}

void printList(Node *head) {
    if (!head) { printf("Empty\n"); return; }
    while (head) { printf("%d", head->data); if (head->next) printf(" -> "); head = head->next; }
    printf("\n");
}

void searchAll(Node *head, int val) {
    int idx = 0, found = 0;
    while (head) {
        if (head->data == val) { printf("Found at index %d\n", idx); found = 1; }
        head = head->next; idx++;
    }
    if (!found) printf("Value not found\n");
}

Node* reverseList(Node *head) {
    Node *prev = NULL, *curr = head, *next;
    while (curr) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    return prev;
}

Node* deleteAllOccurrences(Node *head, int val) {
    while (head && head->data == val) {
        Node *t = head; head = head->next; free(t);
    }
    Node *p = head;
    while (p && p->next) {
        if (p->next->data == val) {
            Node *t = p->next; p->next = t->next; free(t);
        } else p = p->next;
    }
    return head;
}

void freeList(Node *head) {
    Node *t; while (head) { t = head; head = head->next; free(t); }
}

int main() {
    Node *head = NULL;
    int n, v;
    printf("Enter number of initial nodes: ");
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) {
        printf("Value %d: ", i+1); scanf("%d", &v);
        head = append(head, v);
    }

    int choice;
    while (1) {
        printf("\nMenu:\n1.print  2.searchAll  3.reverse  4.deleteAllOcc  5.exit\nChoose: ");
        if (scanf("%d", &choice) != 1) break;
        if (choice == 1) printList(head);
        else if (choice == 2) { printf("Value to search: "); scanf("%d", &v); searchAll(head, v); }
        else if (choice == 3) { head = reverseList(head); printf("Reversed\n"); }
        else if (choice == 4) { printf("Value to delete all occurrences: "); scanf("%d", &v); head = deleteAllOccurrences(head, v); }
        else if (choice == 5) break;
        else printf("Invalid\n");
    }
    freeList(head);
    return 0;
}
