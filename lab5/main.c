#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/types.h>

#define NUM_THREADS 5
#define INC_PER_THREAD 10

int globalNumber = 0;
pthread_mutex_t mutex1;   // shared lock

void *count(void *junk);

int main(void) {
    int i;
    pthread_t counterThread[NUM_THREADS];

    //init mutex
    if (pthread_mutex_init(&mutex1, NULL) != 0) {
        perror("pthread_mutex_init");
        return 1;
    }

    // seed random for usleep jitter simulation
    srandom((unsigned) getpid());

    // generate 5 threads
    for (i = 0; i < NUM_THREADS; i++) {
        if (pthread_create(&counterThread[i], NULL, count, NULL) != 0) {
            perror("pthread_create");
            return 1;
        }
    }

    //Wait for all threads to finish
    for (i = 0; i < NUM_THREADS; i++) {
        if (pthread_join(counterThread[i], NULL) != 0) {
            perror("pthread_join");
            return 1;
        }
    }

    // destroy mutex
    pthread_mutex_destroy(&mutex1);

    printf("\nFinal globalNumber = %d (expected %d)\n",
           globalNumber, NUM_THREADS * INC_PER_THREAD);

    return 0;
}

void *count(void *junk) {
    int loopCount = 0;

    while (loopCount < INC_PER_THREAD) {

        // LOCK during critical section
        pthread_mutex_lock(&mutex1);

        int tmpNumber = globalNumber;

        printf("counter: %d, Thread: %lu, PID: %d\n",
               tmpNumber, (unsigned long)pthread_self(), (int)getpid());

        tmpNumber++;
        globalNumber = tmpNumber;

        pthread_mutex_unlock(&mutex1);
        // LOCK done

        usleep((useconds_t)(random() % 2));

        loopCount++;
    }

    return NULL;
}