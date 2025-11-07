/* day3.c
   (a) dynamic array passed to print
   (b) dynamically allocate two matrices and print
   (c) add matrices
   (d) multiply matrices
   Compile: gcc day3.c -o day3
   Run: ./day3
*/
#include <stdio.h>
#include <stdlib.h>

void printArray(int *arr, int n) {
    printf("Array elements: ");
    for (int i = 0; i < n; ++i) printf("%d ", arr[i]);
    printf("\n");
}

int **allocMatrix(int r, int c) {
    int **m = malloc(r * sizeof(int*));
    if (!m) { perror("malloc"); exit(EXIT_FAILURE); }
    for (int i = 0; i < r; ++i) {
        m[i] = malloc(c * sizeof(int));
        if (!m[i]) { perror("malloc"); exit(EXIT_FAILURE); }
    }
    return m;
}

void freeMatrix(int **m, int r) {
    for (int i = 0; i < r; ++i) free(m[i]);
    free(m);
}

void printMatrix(int **m, int r, int c) {
    for (int i = 0; i < r; ++i) {
        for (int j = 0; j < c; ++j) printf("%d ", m[i][j]);
        printf("\n");
    }
}

int **addMatrix(int **a, int **b, int r, int c) {
    int **res = allocMatrix(r, c);
    for (int i = 0; i < r; ++i)
        for (int j = 0; j < c; ++j)
            res[i][j] = a[i][j] + b[i][j];
    return res;
}

int **multiplyMatrix(int **a, int ar, int ac, int **b, int br, int bc) {
    if (ac != br) return NULL;
    int **res = allocMatrix(ar, bc);
    for (int i = 0; i < ar; ++i)
        for (int j = 0; j < bc; ++j) {
            res[i][j] = 0;
            for (int k = 0; k < ac; ++k)
                res[i][j] += a[i][k] * b[k][j];
        }
    return res;
}

int main() {
    int n;
    printf("Day 3a: Enter size of array: ");
    if (scanf("%d", &n) != 1 || n <= 0) { printf("Invalid size.\n"); return 0; }
    int *arr = malloc(n * sizeof(int));
    if (!arr) { perror("malloc"); return 0; }
    for (int i = 0; i < n; ++i) {
        printf("arr[%d] = ", i);
        scanf("%d", &arr[i]);
    }
    printArray(arr, n);
    free(arr);

    int r1, c1, r2, c2;
    printf("\nDay 3b: Enter rows and cols of matrix A: ");
    scanf("%d %d", &r1, &c1);
    printf("Enter rows and cols of matrix B: ");
    scanf("%d %d", &r2, &c2);

    int **A = allocMatrix(r1, c1);
    int **B = allocMatrix(r2, c2);

    printf("Enter elements of matrix A (%dx%d):\n", r1, c1);
    for (int i = 0; i < r1; ++i)
        for (int j = 0; j < c1; ++j)
            scanf("%d", &A[i][j]);

    printf("Enter elements of matrix B (%dx%d):\n", r2, c2);
    for (int i = 0; i < r2; ++i)
        for (int j = 0; j < c2; ++j)
            scanf("%d", &B[i][j]);

    printf("\nMatrix A:\n"); printMatrix(A, r1, c1);
    printf("\nMatrix B:\n"); printMatrix(B, r2, c2);

    if (r1 == r2 && c1 == c2) {
        int **S = addMatrix(A, B, r1, c1);
        printf("\nSum (A + B):\n"); printMatrix(S, r1, c1);
        freeMatrix(S, r1);
    } else {
        printf("\nCannot add matrices with different dimensions.\n");
    }

    int **P = multiplyMatrix(A, r1, c1, B, r2, c2);
    if (P) {
        printf("\nProduct (A x B):\n"); printMatrix(P, r1, c2);
        freeMatrix(P, r1);
    } else {
        printf("\nCannot multiply: columns of A must equal rows of B.\n");
    }

    freeMatrix(A, r1);
    freeMatrix(B, r2);
    return 0;
}
