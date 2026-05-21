/**
 *
 * COE 628 - Operating Systems
 * Lab 6
 *
 **/

// if not already compiled run: (wont build in netbeans)
// gcc -pthread -o main main.c
// else if the main executable is already in folder you can just run it
#include <stdlib.h>     /* NULL */
#include <stdio.h>      /* printf */
#include <sys/types.h>  /* pid_t */
#include <unistd.h>     /* getpid */
#include <stdlib.h>     /* exit, EXIT_FAILURE */
#include <sys/wait.h>   /* wait */
#include <pthread.h>
#include <time.h>

#define PRODUCER_NO 5   // Number of producers
#define NUM_PRODUCED 20 // Number of items to be produced

void *generator_function(void *);
void *print_function(void *);
long sum; /* Sum of generated values*/
long finished_producers; /* number of the producer that finished producing */

// C: Mutex declaration and initialization
static pthread_mutex_t mutex1 = PTHREAD_MUTEX_INITIALIZER;

// F: Condition variable declaration and initialization
static pthread_cond_t cond1 = PTHREAD_COND_INITIALIZER;

int main(void) {
    int i;
    pthread_t generator_threads[PRODUCER_NO];
    pthread_t print_thread;

    /* initialize random seed: */
    srand(time(NULL));
    sum = 0;
    finished_producers = 0;

    // A: Creates five generator thread
    for (i = 0; i < PRODUCER_NO; i++) {
        if (pthread_create(&generator_threads[i], NULL, generator_function, NULL) != 0) {
            perror("pthread_create");
            exit(EXIT_FAILURE);
        }
    }

    // D: Creates print thread
    if (pthread_create(&print_thread, NULL, print_function, NULL) != 0) {
        perror("pthread_create");
        exit(EXIT_FAILURE);
    }

    // B: Makes sure that all generator threads has finished before proceeding
    for (i = 0; i < PRODUCER_NO; i++) {
        if (pthread_join(generator_threads[i], NULL) != 0) {
            perror("pthread_join");
            exit(EXIT_FAILURE);
        }
    }

    // E: Makes sure that print thread has finished before proceeding
    if (pthread_join(print_thread, NULL) != 0) {
        perror("pthread_join");
        exit(EXIT_FAILURE);
    }

    return 0;
}

void *generator_function(void *junk) {
    long counter = 0;
    long sum_this_generator = 0;

    while (counter < NUM_PRODUCED) {
        pthread_mutex_lock(&mutex1); // lock critical section

        long tmpNumber = sum;
        long rnd_number = 1; // rand() % 10;
        // can make = 1, output should be 100 (20 loops*5 threads)

        printf("current sum of the generated number up to now is %ld going to add %ld to it.\n",
               tmpNumber, rnd_number);

        sum = tmpNumber + rnd_number;

        pthread_mutex_unlock(&mutex1); // unlock critical section

        counter++;
        sum_this_generator += rnd_number;
        usleep(1000);
    }

    printf("--+---+----+----------+---------+---+--+---+------+----\n");
    printf("The sum of produced items for this number generator at the end is: %ld \n",
           sum_this_generator);
    printf("--+---+----+----------+---------+---+--+---+------+----\n");

    pthread_mutex_lock(&mutex1);
    finished_producers++;

    // H: If all generator has finished fire signal for condition variable
    if (finished_producers == PRODUCER_NO) {
        pthread_cond_signal(&cond1);
    }

    pthread_mutex_unlock(&mutex1);

    return 0;
}

void *print_function(void *junk) {
    pthread_mutex_lock(&mutex1);

    // G: Wait until all generator has finished
    while (finished_producers < PRODUCER_NO) {
        pthread_cond_wait(&cond1, &mutex1);
    }

    printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
    printf("The value of counter at the end is: %ld \n", sum);
    printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");

    pthread_mutex_unlock(&mutex1);
    return 0;
}