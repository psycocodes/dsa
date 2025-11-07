/* day7.c
   - Stack (push/pop/print) using array
   - Queue (enqueue/dequeue/print) using linked list
   - Queue implemented using two stacks (array stacks)
   Compile: gcc day7.c -o day7
   Run: ./day7
*/
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAXS 1000

/* ---------- Stack (array) ---------- */
typedef struct {
    int data[MAXS];
    int top;
} Stack;

void initStack(Stack *s) { s->top = -1; }
bool isStackEmpty(Stack *s) { return s->top == -1; }
bool isStackFull(Stack *s) { return s->top == MAXS - 1; }
void push(Stack *s, int v) { if (!isStackFull(s)) s->data[++s->top] = v; else printf("Stack overflow\n"); }
int pop(Stack *s) { if (!isStackEmpty(s)) return s->data[s->top--]; printf("Stack underflow\n"); return -1; }
void printStack(Stack *s) {
    if (isStackEmpty(s)) { printf("Stack empty\n"); return; }
    for (int i = s->top; i >= 0; --i) printf("%d ", s->data[i]); printf("\n");
}

/* ---------- Queue (linked list) ---------- */
typedef struct QNode { int data; struct QNode *next; } QNode;
typedef struct { QNode *front, *rear; } Queue;

Queue* createQueue() { Queue *q = malloc(sizeof(Queue)); q->front = q->rear = NULL; return q; }
void enqueue(Queue *q, int v) {
    QNode *n = malloc(sizeof(QNode)); n->data = v; n->next = NULL;
    if (!q->rear) q->front = q->rear = n;
    else { q->rear->next = n; q->rear = n; }
}
int dequeue(Queue *q) {
    if (!q->front) { printf("Queue empty\n"); return -1; }
    QNode *t = q->front; int v = t->data; q->front = q->front->next;
    if (!q->front) q->rear = NULL;
    free(t); return v;
}
void printQueue(Queue *q) {
    if (!q->front) { printf("Queue empty\n"); return; }
    QNode *p = q->front;
    while (p) { printf("%d ", p->data); p = p->next; } printf("\n");
}

/* ---------- Queue using two stacks ---------- */
typedef struct {
    Stack s1, s2;
} TwoStackQueue;

void initTwoStackQueue(TwoStackQueue *q) { initStack(&q->s1); initStack(&q->s2); }
void tq_enqueue(TwoStackQueue *q, int v) { push(&q->s1, v); }
int tq_dequeue(TwoStackQueue *q) {
    if (isStackEmpty(&q->s2)) {
        while (!isStackEmpty(&q->s1)) {
            push(&q->s2, pop(&q->s1));
        }
    }
    if (isStackEmpty(&q->s2)) { printf("Queue empty\n"); return -1; }
    return pop(&q->s2);
}
void tq_print(TwoStackQueue *q) {
    // Non-trivial to print queue order without altering stacks; do simple approach: copy and print
    Stack tmp1 = q->s1, tmp2 = q->s2;
    // Elements in s2 (top->bottom) are front->...
    if (tmp2.top >= 0) {
        for (int i = tmp2.top; i >= 0; --i) printf("%d ", tmp2.data[i]);
    }
    // Elements in s1 (bottom->top) are ...->rear, so print from 0..top
    for (int i = 0; i <= tmp1.top; ++i) printf("%d ", tmp1.data[i]);
    printf("\n");
}

int main() {
    Stack st; initStack(&st);
    Queue *q = createQueue();
    TwoStackQueue tq; initTwoStackQueue(&tq);

    int ch, val;
    while (1) {
        printf("\nMenu:\n1.push stack 2.pop stack 3.print stack\n4.enqueue queue 5.dequeue queue 6.print queue\n7.tq enqueue 8.tq dequeue 9.tq print\n10.exit\nChoose: ");
        if (scanf("%d", &ch) != 1) break;
        switch (ch) {
            case 1: printf("val: "); scanf("%d", &val); push(&st, val); break;
            case 2: printf("popped: %d\n", pop(&st)); break;
            case 3: printStack(&st); break;
            case 4: printf("val: "); scanf("%d", &val); enqueue(q, val); break;
            case 5: printf("dequeued: %d\n", dequeue(q)); break;
            case 6: printQueue(q); break;
            case 7: printf("val: "); scanf("%d", &val); tq_enqueue(&tq, val); break;
            case 8: printf("tq dequeued: %d\n", tq_dequeue(&tq)); break;
            case 9: tq_print(&tq); break;
            case 10: return 0;
            default: printf("Invalid\n");
        }
    }
    return 0;
}
