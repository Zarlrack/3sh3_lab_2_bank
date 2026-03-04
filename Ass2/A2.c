#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <semaphore.h>
#include <stdbool.h>


bool sleep = false;
int students_left = 0;
pthread_mutex_t lock;
sem_t students; 
sem_t TAs;

void* student(void* id)
{
    int needs_help = 1;

    while (needs_help) {
        // try to get help
        pthread_mutex_lock(&lock);

        if (students_left < 3) { // if there are less than 3 students waiting
            students_left++;
            printf("  (S%d) Sitting in hallway. Waiting = %d\n", id, students_left);

            // notify TA that a student is waiting (add one to students semaphore)
            sem_post(&students);

            pthread_mutex_unlock(&lock);

            /*wait until TA semaphore is greater than 0 (TA is ready to help this student).
            Once TA is ready, sem_wait() decrements the TA semaphore by 1, which should set it
            back to 0 (TA is no longer ready for another student) */
            sem_wait(&TAs);

            printf("  (S%d) Getting help now!\n", id);
            needs_help = 0; // assume one help session is enough

        } else {
            // no chairs available: leave and try later
            printf("  (S%d) No chairs available, will resume programming and return later.\n", id);
            pthread_mutex_unlock(&lock);
        }
    }
    pthread_exit(0);
}

void* TA(void* param) {
    while (students_left > 0) {
        // wait for a student to arrive (decrement students semaphore)
        sem_wait(&students);

        pthread_mutex_lock(&lock);
        students_left--;
        pthread_mutex_unlock(&lock);

        sem_post(&TAs); // signal that TA is available
    }
}

int main(int argc, char* argv[]) {

    pthread_t threads[5];
    pthread_mutex_init(&lock, NULL);
    sem_init(&TAs, 0, 0); 
    sem_init(&students, 0, 0); 
    int id = 0;

    //random number between 1 and 10
    srand(time(NULL));
    int num_students = rand() % 10 + 1;
    students_left = num_students;
    printf("Number of students = %d\n", num_students);

    pthread_create(&threads[1], NULL, TA, argv[1]);
    for (int i = 0; i < num_students; i++) 
    {
        id++; // random student ID
        pthread_create(&threads[i], NULL, student, (void*)id);
    }
    // Wait for threads to exit
    for (int i = 0; i < num_students+1; i++) pthread_join(threads[i], NULL);
    
    sem_destroy(&TAs);
    sem_destroy(&students);
    pthread_mutex_destroy(&lock);
    return 0;
}

