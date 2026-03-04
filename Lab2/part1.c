#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

int amount = 0; 
pthread_mutex_t lock;

void* deposit(void* param) {
    int val = atoi((char*)param);
    pthread_mutex_lock(&lock);
    amount += val;
    printf("Deposit amount = %d\n", amount);
    pthread_mutex_unlock(&lock);
    pthread_exit(0);
}

void* withdraw(void* param) {
    int val = atoi((char*)param);
    pthread_mutex_lock(&lock);
    amount -= val;
    printf("Withdrawal amount = %d\n", amount);
    pthread_mutex_unlock(&lock);
    pthread_exit(0);
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        printf("Usage: ./PLmutex <deposit_amount> <withdraw_amount>\n");
        return 1;
    }

    pthread_t threads[6];
    pthread_mutex_init(&lock, NULL);

    // Create 3 deposit threads and 3 withdrawal threads
    for (int i = 0; i < 3; i++) {
        if (pthread_create(&threads[i], NULL, deposit, argv[1]) != 0)
            perror("Failed to create deposit thread");
        if (pthread_create(&threads[i+3], NULL, withdraw, argv[2]) != 0)
            perror("Failed to create withdraw thread");
    }

    for (int i = 0; i < 6; i++) pthread_join(threads[i], NULL);

    printf("Final amount = %d\n", amount);
    pthread_mutex_destroy(&lock);
    return 0;
}