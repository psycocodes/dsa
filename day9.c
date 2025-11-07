/* day9.c
   Implements Bubble, Insertion, Selection sorts operating on dynamically allocated arrays.
   Menu allows choosing sort and prints sorted array.
   Compile: gcc day9.c -o day9
   Run: ./day9
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n-1; ++i)
        for (int j = 0; j < n-i-1; ++j)
            if (arr[j] > arr[j+1]) {
                int t = arr[j]; arr[j] = arr[j+1]; arr[j+1] = t;
            }
}

void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; ++i) {
        int key = arr[i]; int j = i-1;
        while (j >= 0 && arr[j] > key) { arr[j+1] = arr[j]; j--; }
        arr[j+1] = key;
    }
}

void selectionSort(int arr[], int n) {
    for (int i = 0; i < n-1; ++i) {
        int min = i;
        for (int j = i+1; j < n; ++j) if (arr[j] < arr[min]) min = j;
        int t = arr[i]; arr[i] = arr[min]; arr[min] = t;
    }
}

void printArr(int arr[], int n) {
    for (int i = 0; i < n; ++i) printf("%d ", arr[i]);
    printf("\n");
}

int* cloneArray(int *a, int n) {
    int *b = malloc(n * sizeof(int));
    if (!b) { perror("malloc"); exit(EXIT_FAILURE); }
    for (int i = 0; i < n; ++i) b[i] = a[i];
    return b;
}

int main() {
    int n;
    printf("Enter size of array: ");
    if (scanf("%d", &n) != 1 || n <= 0) return 0;
    int *arr = malloc(n * sizeof(int));
    if (!arr) { perror("malloc"); return 0; }
    printf("Enter elements:\n");
    for (int i = 0; i < n; ++i) scanf("%d", &arr[i]);

    int choice;
    while (1) {
        printf("\nSort Menu:\n1.Bubble 2.Insertion 3.Selection 4.Print original 5.Exit\nChoose: ");
        if (scanf("%d", &choice) != 1) break;
        int *working;
        clock_t start, end;
        double cpu_time;
        switch (choice) {
            case 1:
                working = cloneArray(arr, n);
                start = clock();
                bubbleSort(working, n);
                end = clock();
                cpu_time = (double)(end - start) / CLOCKS_PER_SEC;
                printf("After Bubble Sort: "); printArr(working, n);
                printf("CPU time: %.6f sec\n", cpu_time);
                free(working);
                break;
            case 2:
                working = cloneArray(arr, n);
                start = clock();
                insertionSort(working, n);
                end = clock();
                cpu_time = (double)(end - start) / CLOCKS_PER_SEC;
                printf("After Insertion Sort: "); printArr(working, n);
                printf("CPU time: %.6f sec\n", cpu_time);
                free(working);
                break;
            case 3:
                working = cloneArray(arr, n);
                start = clock();
                selectionSort(working, n);
                end = clock();
                cpu_time = (double)(end - start) / CLOCKS_PER_SEC;
                printf("After Selection Sort: "); printArr(working, n);
                printf("CPU time: %.6f sec\n", cpu_time);
                free(working);
                break;
            case 4:
                printf("Original array: "); printArr(arr, n); break;
            case 5:
                free(arr); return 0;
            default:
                printf("Invalid\n");
        }
    }
    free(arr);
    return 0;
}
