#include <stdio.h>
#include <pthread.h>

#define NH 4
#define TERMINOS 100000000LL
typedef struct { long long ini, fin; double suma; } Bloque;

static void *calcular(void *arg) {
    Bloque *b = arg;
    double s = 0.0;
    for (long long k = b->ini; k < b->fin; k++) {
        double t = 1.0 / (2.0*(double)k + 1.0);
        s += (k % 2 == 0) ? t : -t;
    }
    b->suma = s;
    return NULL;
}
int main(void) {
    pthread_t h[NH]; Bloque b[NH]; double suma = 0.0;
    for (int i = 0; i < NH; i++) {
        b[i].ini = (TERMINOS/NH)*i;
        b[i].fin = (i == NH-1) ? TERMINOS : (TERMINOS/NH)*(i+1);
        b[i].suma = 0;
        if (pthread_create(&h[i], NULL, calcular, &b[i]) != 0) {
            perror("pthread_create"); return 1;
        }
    }
    for (int i = 0; i < NH; i++) { pthread_join(h[i], NULL); suma += b[i].suma; }
    printf("Pi aproximado = %.12f\n", 4.0*suma);
    return 0;
}
