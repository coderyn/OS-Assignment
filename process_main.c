#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/wait.h>
#include "mergesort.h"

typedef struct {
    int *arr;
    int left, right, id;
}Task;

//Thread sorting function
static void *sort_thread(void *arg){
    Task *t = arg;

    printf("[PID %ld] Thread %d (ID %lu): indexes %d-%d\n",
        (long)getpid(),
        t -> id,
        (unsigned long)pthread_self(),
        t -> left,
        t ->right);

    mergeSort(t ->arr, t->left, t ->right);

    printf("[PID %ld] Thread %d completed\n",
           (long)getpid(), t->id);
    
           return NULL;
}


// Sort one chunk using two threads
static int sort_chunk(int *arr, int left, int right) {
    int mid = left + (right - left) / 2;

    Task tasks[2] = {
        {arr, left, mid, 1},
        {arr, mid + 1, right, 2}
    };

    pthread_t threads[2];

    // Create worker threads
    if (pthread_create(&threads[0], NULL,
                       sort_thread, &tasks[0]) != 0) {
        return 1;
    }

    if (pthread_create(&threads[1], NULL,
                       sort_thread, &tasks[1]) != 0) {
        pthread_join(threads[0], NULL);
        return 1;
    }

    // Wait for both threads
    int r1 = pthread_join(threads[0], NULL);
    int r2 = pthread_join(threads[1], NULL);

    if (r1 || r2) {
        return 1;
    }

    // Merge sorted halves
    if (left < right) {
        merge(arr, left, mid, right);
    }

    // Verify sorted chunk
    for (int i = left + 1; i <= right; i++) {
        if (arr[i - 1] > arr[i]) {
            return 1;
        }
    }

    return 0;
}
int main(int argc, char **argv) {

    setvbuf(stdout, NULL, _IOLBF, 0);

    // Check worker configuration
    if (argc != 2) {
        fprintf(stderr, "Usage: %s 1|2|4\n", argv[0]);
        return 1;
    }

    int workers = atoi(argv[1]);

    if (workers != 1 && workers != 2 && workers != 4) {
        fprintf(stderr, "Choose 1, 2 or 4 workers.\n");
        return 1;
    }

    // Open dataset
    FILE *file = fopen(
        "CSN6214 Assignment dataset_1000000.txt", "r"
    );

    if (!file) {
        perror("Dataset");
        return 1;
    }

    int count = 0;
    int capacity = 1000000;
    int number;

    int *arr = malloc(capacity * sizeof *arr);

    if (!arr) {
        fclose(file);
        return 1;
    }

    // Load integers from dataset
    int result;

    while ((result = fscanf(file, "%d", &number)) == 1) {

        if (count == capacity) {
            fprintf(stderr, "Dataset exceeds capacity.\n");
            free(arr);
            fclose(file);
            return 1;
        }

        arr[count++] = number;
    }

    if (result != EOF || ferror(file) ||
        count < workers * 2) {

        fprintf(stderr, "Invalid or insufficient dataset.\n");

        free(arr);
        fclose(file);
        return 1;
    }

    fclose(file);

    printf("Loaded %d integers. Parent PID: %ld\n",
           count, (long)getpid());

    printf("Workers: %d | Threads per worker: 2\n",
           workers);

    pid_t pids[4];

    int created = 0;
    int failed = 0;


       // Create child processes
    for (int i = 0; i < workers; i++) {

        int left = count * i / workers;

        int right = count * (i + 1) / workers - 1;

        pid_t pid = fork();

        if (pid < 0) {
            perror("fork");
            failed = 1;
            break;
        }

        // Child process
        if (pid == 0) {

            printf(
                "Worker %d PID %ld (parent %ld): "
                "indexes %d-%d (%d integers)\n",
                i + 1,
                (long)getpid(),
                (long)getppid(),
                left,
                right,
                right - left + 1
            );

            int status = sort_chunk(arr, left, right);

            printf(
                "Worker %d: chunk verification %s\n",
                i + 1,
                status == 0 ? "PASSED" : "FAILED"
            );

            free(arr);
            _exit(status);
        }

        pids[created++] = pid;
    }

    // Parent waits for child processes
    for (int i = 0; i < created; i++) {

        int status;

        if (waitpid(pids[i], &status, 0) < 0 ||
            !WIFEXITED(status) ||
            WEXITSTATUS(status) != 0) {

            failed = 1;

        } else {

            printf(
                "Parent: child PID %ld completed\n",
                (long)pids[i]
            );
        }
    }

     printf("Worker test: %s\n",
           failed ? "FAILED" : "PASSED");

    printf("IPC and final global merge are pending "
           "Member 3 integration.\n");

    free(arr);

    return failed;
}


