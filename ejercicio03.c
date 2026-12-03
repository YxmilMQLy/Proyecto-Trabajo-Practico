#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define N 10000000
#define NH 4
static int *numeros;
static long long primos_total = 0;
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

typedef struct { int ini, fin; } Rango;

static int primo(int n) {
    if (n < 2) return 0;
    if (n == 2) return 1;
    if (n % 2 == 0) return 0;
    for (int d = 3; (long long)d*d <= n; d += 2)
        if (n % d == 0) return 0;
    return 1;
}
static void *contar(void *arg) {
    Rango *r = arg;
    long long local = 0;
    for (int i = r->ini; i < r->fin; i++)
        if (primo(numeros[i])) local++;
    pthread_mutex_lock(&mutex);
    primos_total += local;
    pthread_mutex_unlock(&mutex);
    return NULL;
}
int main(void) {
    pthread_t h[NH]; Rango r[NH];
    numeros = malloc((size_t)N * sizeof *numeros);
    if (!numeros) { perror("malloc"); return 1; }
    srand(2026);
    for (int i = 0; i < N; i++) numeros[i] = 1 + rand() % 1000000;
    for (int i = 0; i < NH; i++) {
        r[i].ini = i * (N/NH);
        r[i].fin = (i == NH-1) ? N : (i+1)*(N/NH);
        if (pthread_create(&h[i], NULL, contar, &r[i]) != 0) {
            perror("pthread_create"); free(numeros); return 1;
        }
    }
    for (int i = 0; i < NH; i++) pthread_join(h[i], NULL);
    printf("Cantidad de primos: %lld\n", primos_total);
    free(numeros); pthread_mutex_destroy(&mutex);
    return 0;
}
