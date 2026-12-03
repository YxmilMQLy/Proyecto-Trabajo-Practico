#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define TAM 5
#define CANT 10
static int buffer[TAM], entrada = 0, salida = 0;
static sem_t vacios, llenos;
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

static void *productor(void *arg) {
    int id = *(int *)arg;
    for (int i = 0; i < CANT; i++) {
        int v = rand() % 1000;
        sem_wait(&vacios);
        pthread_mutex_lock(&mutex);
        buffer[entrada] = v; entrada = (entrada + 1) % TAM;
        printf("Productor %d inserto %d\n", id, v);
        pthread_mutex_unlock(&mutex);
        sem_post(&llenos); usleep(50000);
    }
    return NULL;
}
static void *consumidor(void *arg) {
    int id = *(int *)arg;
    for (int i = 0; i < CANT; i++) {
        sem_wait(&llenos);
        pthread_mutex_lock(&mutex);
        int v = buffer[salida]; salida = (salida + 1) % TAM;
        printf("Consumidor %d extrajo %d\n", id, v);
        pthread_mutex_unlock(&mutex);
        sem_post(&vacios); usleep(70000);
    }
    return NULL;
}
int main(void) {
    pthread_t p[2], c[2]; int ip[2] = {1,2}, ic[2] = {1,2};
    srand((unsigned)time(NULL));
    sem_init(&vacios, 0, TAM); sem_init(&llenos, 0, 0);
    for (int i = 0; i < 2; i++) pthread_create(&p[i], NULL, productor, &ip[i]);
    for (int i = 0; i < 2; i++) pthread_create(&c[i], NULL, consumidor, &ic[i]);
    for (int i = 0; i < 2; i++) pthread_join(p[i], NULL);
    for (int i = 0; i < 2; i++) pthread_join(c[i], NULL);
    sem_destroy(&vacios); sem_destroy(&llenos); pthread_mutex_destroy(&mutex);
    return 0;
}
