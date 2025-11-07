/* day6.c
   Polynomial implemented with linked list (coef, exp):
   a. create node
   b. insert term (keeps descending exponents)
   c. print poly
   d. add poly
   e. multiply poly
   f. evaluate poly at x
   Compile: gcc day6.c -o day6 -lm
   Run: ./day6
*/
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct Term {
    int coef;
    int exp;
    struct Term *next;
} Term;

Term* newTerm(int c, int e) {
    Term *t = malloc(sizeof(Term));
    if (!t) { perror("malloc"); exit(EXIT_FAILURE); }
    t->coef = c; t->exp = e; t->next = NULL; return t;
}

// inserts term into poly keeping descending exponents and combining like terms
Term* insertTerm(Term *poly, int coef, int exp) {
    if (coef == 0) return poly;
    Term *t = newTerm(coef, exp);
    if (!poly || exp > poly->exp) {
        t->next = poly; return t;
    }
    Term *p = poly, *prev = NULL;
    while (p && p->exp >= exp) {
        if (p->exp == exp) {
            p->coef += coef;
            free(t);
            if (p->coef == 0) { // remove term
                if (prev) { prev->next = p->next; free(p); }
                else { Term *tmp = p->next; free(p); return tmp; }
            }
            return poly;
        }
        prev = p; p = p->next;
    }
    prev->next = t; t->next = p;
    return poly;
}

void printPoly(Term *poly) {
    if (!poly) { printf("0\n"); return; }
    int first = 1;
    while (poly) {
        if (!first && poly->coef > 0) printf(" + ");
        if (poly->exp == 0) printf("%d", poly->coef);
        else if (poly->exp == 1) {
            if (poly->coef == 1) printf("x");
            else if (poly->coef == -1) printf("-x");
            else printf("%dx", poly->coef);
        } else {
            if (poly->coef == 1) printf("x^%d", poly->exp);
            else if (poly->coef == -1) printf("-x^%d", poly->exp);
            else printf("%dx^%d", poly->coef, poly->exp);
        }
        first = 0; poly = poly->next;
    }
    printf("\n");
}

Term* addPoly(Term *p1, Term *p2) {
    Term *res = NULL;
    while (p1) { res = insertTerm(res, p1->coef, p1->exp); p1 = p1->next; }
    while (p2) { res = insertTerm(res, p2->coef, p2->exp); p2 = p2->next; }
    return res;
}

Term* multiplyPoly(Term *p1, Term *p2) {
    Term *res = NULL;
    for (Term *a = p1; a; a = a->next) {
        for (Term *b = p2; b; b = b->next) {
            res = insertTerm(res, a->coef * b->coef, a->exp + b->exp);
        }
    }
    return res;
}

long long evaluatePoly(Term *poly, long long x) {
    long long sum = 0;
    while (poly) {
        long long term = (long long)poly->coef;
        long long p = 1;
        for (int i = 0; i < poly->exp; ++i) p *= x;
        sum += term * p;
        poly = poly->next;
    }
    return sum;
}

void freePoly(Term *poly) {
    Term *t;
    while (poly) { t = poly; poly = poly->next; free(t); }
}

int main() {
    Term *p1 = NULL, *p2 = NULL;
    int n, c, e;
    printf("Create first polynomial:\nHow many terms? ");
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) {
        printf("coef exp: "); scanf("%d %d", &c, &e);
        p1 = insertTerm(p1, c, e);
    }
    printf("P1: "); printPoly(p1);

    printf("\nCreate second polynomial:\nHow many terms? ");
    scanf("%d", &n);
    for (int i = 0; i < n; ++i) {
        printf("coef exp: "); scanf("%d %d", &c, &e);
        p2 = insertTerm(p2, c, e);
    }
    printf("P2: "); printPoly(p2);

    Term *sum = addPoly(p1, p2);
    printf("\nSum: "); printPoly(sum);

    Term *prod = multiplyPoly(p1, p2);
    printf("Product: "); printPoly(prod);

    long long x;
    printf("\nEvaluate P1 at x = ");
    scanf("%lld", &x);
    printf("P1(%lld) = %lld\n", x, evaluatePoly(p1, x));

    freePoly(p1); freePoly(p2); freePoly(sum); freePoly(prod);
    return 0;
}
