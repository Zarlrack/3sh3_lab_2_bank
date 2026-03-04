#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <semaphore.h>
#include <unistd.h>

sem_t sem_students; // TA waits on this
sem_t sem_ta;       // Student waits on this
pthread_mutex_t mutex_lock;

int waiting_count = 0; // Number of students sitting in chairs

void* student_routine(void* arg) {
    int id = *(int*)arg;

    while (1) {
        // 1. Student programs for a while
        printf("Student %d is programming.\n", id);
        sleep(rand() % 5 + 1);

        // 2. Student seeks help
        printf("Student %d needs help and goes to TA office.\n", id);
        
        pthread_mutex_lock(&mutex_lock);
        if (waiting_count < 3) {
            waiting_count++;
            printf("Student %d takes a seat. Students waiting: %d\n", id, waiting_count);
            
            // Wake up TA if they are sleeping
            sem_post(&sem_students); 
            pthread_mutex_unlock(&mutex_lock);

            // Wait for TA to be ready
            sem_wait(&sem_ta);
            printf("Student %d got help from TA.\n", id);
            
            // Leave after receiving help (simulated by loop restart)
            break; 
        } else {
            // No chairs available
            printf("Student %d: No chairs. Student Leaves.\n", id);
            pthread_mutex_unlock(&mutex_lock);
        }
    }
    pthread_exit(0);
}

void* ta_routine(void* arg) {
    while (1) {
        // TA sleeps until a student wakes them
        printf("TA is napping...\n");
        sem_wait(&sem_students);

        pthread_mutex_lock(&mutex_lock);
        waiting_count--; // Student leaves chair to enter office
        sem_post(&sem_ta);    // Signal student that TA is ready
        pthread_mutex_unlock(&mutex_lock);

        // Simulate helping student
        printf("TA is helping a student.\n");
        sleep(rand() % 3 + 1);
        printf("TA finished helping student.\n");
    }
}

int main() {

    //int num_students = 10; 
    int num_students = rand() % 10 + 1; 
    printf("Today we have %d students.\n", num_students);

    pthread_t ta_tid, student_tids[num_students];
    int student_ids[num_students];

    sem_init(&sem_students, 0, 0);
    sem_init(&sem_ta, 0, 0);
    pthread_mutex_init(&mutex_lock, NULL);

    pthread_create(&ta_tid, NULL, ta_routine, NULL);

    for (int i = 0; i < num_students; i++) {
        student_ids[i] = i + 1;
        pthread_create(&student_tids[i], NULL, student_routine, &student_ids[i]);
    }

    for (int i = 0; i < num_students; i++) {
        pthread_join(student_tids[i], NULL);
    }

    printf("All students have been helped. Office hours over.\n");
    sem_destroy(&sem_ta);
    sem_destroy(&sem_students);
    pthread_mutex_destroy(&mutex_lock);
    return 0;
}