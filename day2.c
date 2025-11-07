/* day2.c
   nth Fibonacci: naive recursive and iterative (array) methods.
   Times both using time() and clock().
   Compile: gcc day2.c -o day2
   Run: ./day2
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

long long fib_recursive(int n) {
    if (n <= 0) return 0;
    if (n == 1) return 1;
    return fib_recursive(n-1) + fib_recursive(n-2);
}

long long fib_iterative(int n) {
    if (n <= 0) return 0;
    if (n == 1) return 1;
    long long *arr = malloc((n+1) * sizeof(long long));
    if (!arr) { perror("malloc"); exit(EXIT_FAILURE); }
    arr[0] = 0; arr[1] = 1;
    for (int i = 2; i <= n; ++i) arr[i] = arr[i-1] + arr[i-2];
    long long res = arr[n];
    free(arr);
    return res;
}

int main() {
    int n;
    printf("Enter n (recommended <= 45 for recursive): ");
    if (scanf("%d", &n) != 1) return 0;

    time_t tstart, tend;
    clock_t cstart, cend;
    long long res;

    printf("\n--- Recursive ---\n");
    tstart = time(NULL);
    cstart = clock();
    res = fib_recursive(n);
    cend = clock();
    tend = time(NULL);
    printf("fib_recursive(%d) = %lld\n", n, res);
    printf("time() duration (sec): %ld\n", (long)(tend - tstart));
    printf("clock() duration (sec): %.6f\n", (double)(cend - cstart) / CLOCKS_PER_SEC);

    printf("\n--- Iterative (array) ---\n");
    tstart = time(NULL);
    cstart = clock();
    res = fib_iterative(n);
    cend = clock();
    tend = time(NULL);
    printf("fib_iterative(%d) = %lld\n", n, res);
    printf("time() duration (sec): %ld\n", (long)(tend - tstart));
    printf("clock() duration (sec): %.6f\n", (double)(cend - cstart) / CLOCKS_PER_SEC);

    printf("\nNote: time() resolution is 1 sec; clock() gives CPU time in seconds.\n");
    return 0;
}
