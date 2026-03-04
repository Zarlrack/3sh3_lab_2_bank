#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <semaphore.h>

int amount = 0;
pthread_mutex_t lock;
sem_t empty; // block when amount >= 400
sem_t full;  // block when amount <= 0

void* deposit(void* param) {
    printf("Executing deposit function\n");
    sem_wait(&empty); // Wait if account is full (400)
    pthread_mutex_lock(&lock);
    amount += 100;
    printf("Amount after deposit = %d\n", amount);
    pthread_mutex_unlock(&lock);
    sem_post(&full); // Signal that money is available
    pthread_exit(0);
}

void* withdraw(void* param) {
    printf("Executing Withdraw function\n");
    sem_wait(&full); // Wait if account is empty (0)
    pthread_mutex_lock(&lock);
    amount -= 100;
    printf("Amount after Withdrawal = %d\n", amount);
    pthread_mutex_unlock(&lock);
    sem_post(&empty); // Signal that space is available
    pthread_exit(0);
}

int main(int argc, char* argv[]) {
    pthread_t threads[10];
    pthread_mutex_init(&lock, NULL);
    
    // Initial values: empty slots = 4, full slots = 0 (each unit is $100)
    sem_init(&empty, 0, 4); 
    sem_init(&full, 0, 0);

    for (int i = 0; i < 7; i++) 
        pthread_create(&threads[i], NULL, deposit, argv[1]);
    for (int i = 7; i < 10; i++) 
        pthread_create(&threads[i], NULL, withdraw, argv[1]);

    for (int i = 0; i < 10; i++) pthread_join(threads[i], NULL);

    printf("Final amount = %d\n", amount);
    
    sem_destroy(&empty);
    sem_destroy(&full);
    pthread_mutex_destroy(&lock);
    return 0;
}