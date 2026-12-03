#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define AUTOS 8
static sem_t plazas;
static void *auto_func(void *arg) {
    int id = *(int *)arg;
    printf("Auto %d intentando entrar\n", id);
    sem_wait(&plazas);
    printf("Auto %d estacionado\n", id);
    sleep(2);
    printf("Auto %d saliendo\n", id);
    sem_post(&plazas);
    return NULL;
}
int main(void) {
    pthread_t h[AUTOS]; int ids[AUTOS];
    if (sem_init(&plazas, 0, 3) != 0) { perror("sem_init"); return 1; }
    for (int i = 0; i < AUTOS; i++) {
        ids[i] = i + 1;
        if (pthread_create(&h[i], NULL, auto_func, &ids[i]) != 0) {
            perror("pthread_create"); return 1;
        }
    }
    for (int i = 0; i < AUTOS; i++) pthread_join(h[i], NULL);
    sem_destroy(&plazas);
    return 0;
}
