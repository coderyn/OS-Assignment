#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#include "parallel_mergesort.h"
#include "mergesort.h"

#define MAX_PARALLEL_DEPTH 3

typedef struct {
    int *arr;
    int left;
    int right;
    int depth;
} ThreadArgs;

void parallelMergeSortHelper(int arr[], int left, int right, int depth);

void *threadMergeSort(void *arg) {
    ThreadArgs *args = (ThreadArgs *)arg;

    parallelMergeSortHelper(
        args->arr,
        args->left,
        args->right,
        args->depth
    );

    return NULL;
}

void parallelMergeSortHelper(int arr[], int left, int right, int depth) {

    if (left >= right) {
        return;
    }

    // Stop creating threads after reaching the maximum depth
    if (depth >= MAX_PARALLEL_DEPTH) {
        mergeSort(arr, left, right);
        return;
    }

    int mid = left + (right - left) / 2;

    pthread_t thread;

    ThreadArgs args = {
        arr,
        left,
        mid,
        depth + 1
    };

    // Create a thread to sort the left half
    int result = pthread_create(
        &thread,
        NULL,
        threadMergeSort,
        &args
    );

    // Sort the right half using the current thread
    parallelMergeSortHelper(arr, mid + 1, right, depth + 1);

    if (result == 0) {

        // Wait for the left half to finish
        pthread_join(thread, NULL);

    } else {

        // If thread creation fails, sort the left half sequentially
        mergeSort(arr, left, mid);
    }

    // Merge both sorted halves
    merge(arr, left, mid, right);
}

void parallelMergeSort(int arr[], int left, int right) {
    parallelMergeSortHelper(arr, left, right, 0);
}