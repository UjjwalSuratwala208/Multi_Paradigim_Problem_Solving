# include <stdio.h>
# include <stdlib.h>

/*
  Comparison function for qsort().
  Returns:
    <0 if a<b, 0 if equal, >0 if a>b
*/
int cmp_int(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}

/* Mean = sum of all values / count */
double mean(const int *arr, int n) {
    long long sum = 0;                 // long long to avoid overflow for large sums
    for (int i = 0; i < n; i++) sum += arr[i];
    return (double)sum / (double)n;
}

/*
  Median:
  - Sort a copy of the array
  - If n is odd: middle element
  - If n is even: average of the two middle elements
*/
double median(const int *arr, int n) {
    int *copy = (int *)malloc(n * sizeof(int));
    if (!copy) return 0.0;             // basic safety check

    // Copy input array so we don't modify the original
    for (int i = 0; i < n; i++) copy[i] = arr[i];

    // Sort the copy
    qsort(copy, n, sizeof(int), cmp_int);

    double med;
    if (n % 2 == 1) {
        med = (double)copy[n / 2];
    } else {
        med = (copy[n / 2 - 1] + copy[n / 2]) / 2.0;
    }

    free(copy);
    return med;
}

/*
  Mode:
  - Sort a copy of the array
  - Count runs of equal values
  - Return ONE mode (if tie, returns first encountered in sorted order)
*/
int mode(const int *arr, int n) {
    int *copy = (int *)malloc(n * sizeof(int));
    if (!copy) return 0;               // basic safety check

    // Copy and sort
    for (int i = 0; i < n; i++) copy[i] = arr[i];
    qsort(copy, n, sizeof(int), cmp_int);

    int bestVal = copy[0], bestCount = 1; // best (mode) value and its frequency
    int curVal  = copy[0], curCount  = 1; // current value and its frequency

    // Scan through sorted array and count frequencies
    for (int i = 1; i < n; i++) {
        if (copy[i] == curVal) {
            curCount++;
        } else {
            // Update best if current run is larger
            if (curCount > bestCount) {
                bestCount = curCount;
                bestVal = curVal;
            }
            // Move to next value
            curVal = copy[i];
            curCount = 1;
        }
    }

    // Final run check
    if (curCount > bestCount) {
        bestCount = curCount;
        bestVal = curVal;
    }

    free(copy);
    return bestVal;
}

int main(void) {
    int n;

    // Input format: n, then n integers
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid input.\n");
        return 1;
    }

    // Allocate array for input integers
    int *arr = (int *)malloc(n * sizeof(int));
    if (!arr) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    // Read n integers
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &arr[i]) != 1) {
            printf("Invalid input.\n");
            free(arr);
            return 1;
        }
    }

    // Print results
    printf("Mean: %.2f\n", mean(arr, n));
    printf("Median: %.2f\n", median(arr, n));
    printf("Mode: %d\n", mode(arr, n));

    free(arr);
    return 0;
}