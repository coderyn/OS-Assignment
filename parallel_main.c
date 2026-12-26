#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "parallel_mergesort.h"

int main(void) {
    FILE *file = fopen("CSN6214 Assignment dataset_1000000.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open file\n");
        return 1;
    }

    int capacity = 1000000;
    int count = 0;
    int *arr = malloc(capacity * sizeof(int));

    while (1) {
        int number;
        int result = fscanf(file, "%d", &number);
        if (result == EOF) {
            break;
        }

        if (result != 1) {
            printf("Error: Dataset contains invalid data.\n");
            free(arr);
            fclose(file);
            return 1;
        }

        // increase array capacity when needed
        if (count == capacity) {
            capacity *= 2;

            int *temp = realloc(arr, capacity * sizeof(int));

            if (temp == NULL) {
                printf("Error: Memory allocation failed\n");
                free(arr);
                fclose(file);
                return 1;
            }

            arr = temp;
        }

        arr[count] = number;
        count++;

    }
    fclose(file);

    if (count == 0) {
        printf("Error: Dataset is empty.\n");
        free(arr);
        return 1;
    }

    printf("Successfully loaded %d integers from the dataset.\n", count);

    // sequential merge sort
    printf("Sorting numbers...\n");

    clock_t start = clock();

    parallelMergeSort(arr, 0, count - 1);

    clock_t end = clock();

    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("Sorting successful!\n");
    printf("Parallel sorting time: %.6f seconds\n", time_taken);
    // verify that numbers are sorted
    int sorted = 1;

    for (int i = 1; i < count; i++) {
        if (arr[i - 1] > arr[i]) {
            sorted = 0;
            break;
        }
    }

    if (sorted) {
        printf("Sorting successful\n");
    } else {
        printf("Sorting failed\n");
    }

    // display the first 10 sorted numbers
    printf("First 10 sorted numbers:\n");

    int displayCount = count < 10 ? count : 10;

    for (int i = 0; i < displayCount; i++){
        printf("%d ", arr[i]);
    }

    printf("\n");
    free(arr);
    return 0;
} 