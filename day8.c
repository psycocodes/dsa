/* day8.c
   BST: insert (iterative), and traversals (inorder, preorder, postorder) both iterative.
   Iterative postorder uses two stacks method.
   Compile: gcc day8.c -o day8
   Run: ./day8
*/
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int val;
    struct Node *left, *right;
} Node;

Node* newNode(int v) {
    Node *n = malloc(sizeof(Node)); if (!n) { perror("malloc"); exit(EXIT_FAILURE); }
    n->val = v; n->left = n->right = NULL; return n;
}

Node* insertIterative(Node *root, int v) {
    if (!root) return newNode(v);
    Node *p = root, *parent = NULL;
    while (p) {
        parent = p;
        if (v < p->val) p = p->left;
        else p = p->right;
    }
    if (v < parent->val) parent->left = newNode(v);
    else parent->right = newNode(v);
    return root;
}

/* Iterative inorder */
void inorderIterative(Node *root) {
    Node **stack = malloc(1000 * sizeof(Node*));
    int top = -1;
    Node *cur = root;
    while (cur || top != -1) {
        while (cur) { stack[++top] = cur; cur = cur->left; }
        cur = stack[top--];
        printf("%d ", cur->val);
        cur = cur->right;
    }
    free(stack);
    printf("\n");
}

/* Iterative preorder */
void preorderIterative(Node *root) {
    if (!root) { printf("\n"); return; }
    Node **stack = malloc(1000 * sizeof(Node*)); int top = -1;
    stack[++top] = root;
    while (top != -1) {
        Node *n = stack[top--];
        printf("%d ", n->val);
        if (n->right) stack[++top] = n->right;
        if (n->left) stack[++top] = n->left;
    }
    free(stack); printf("\n");
}

/* Iterative postorder using two stacks */
void postorderIterative(Node *root) {
    if (!root) { printf("\n"); return; }
    Node **s1 = malloc(1000 * sizeof(Node*));
    Node **s2 = malloc(1000 * sizeof(Node*));
    int t1 = -1, t2 = -1;
    s1[++t1] = root;
    while (t1 != -1) {
        Node *n = s1[t1--];
        s2[++t2] = n;
        if (n->left) s1[++t1] = n->left;
        if (n->right) s1[++t1] = n->right;
    }
    while (t2 != -1) printf("%d ", s2[t2--]->val);
    printf("\n");
    free(s1); free(s2);
}

/* Free tree */
void freeTree(Node *root) {
    if (!root) return;
    freeTree(root->left); freeTree(root->right); free(root);
}

int main() {
    Node *root = NULL;
    int n, v;
    printf("How many nodes to insert? ");
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) {
        printf("Value: "); scanf("%d", &v);
        root = insertIterative(root, v);
    }
    printf("Inorder (iterative): "); inorderIterative(root);
    printf("Preorder (iterative): "); preorderIterative(root);
    printf("Postorder (iterative): "); postorderIterative(root);
    freeTree(root);
    return 0;
}
