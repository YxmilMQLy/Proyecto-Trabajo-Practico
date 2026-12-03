#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/wait.h>
#include <time.h>

#define N 10000000
static int *a, objetivo;
typedef struct { int ini, fin, indice; } Rango;

static void *fecha_terminal(void *x) {
    (void)x;
    for (int i = 0; i < 11; i++) {
        time_t t = time(NULL);
        printf("Fecha consola: %s", ctime(&t));
        sleep(2);
    }
    return NULL;
}
static void *fecha_txt(void *x) {
    (void)x;
    FILE *f = fopen("fechas_hilo.txt", "a");
    if (!f) { perror("fopen"); return NULL; }
    for (int i = 0; i < 8; i++) {
        time_t t = time(NULL);
        fprintf(f, "Fecha archivo: %s", ctime(&t));
        fflush(f); sleep(3);
    }
    fclose(f); return NULL;
}
static void *buscar(void *x) {
    Rango *r = x; r->indice = -1;
    for (int i = r->ini; i < r->fin; i++)
        if (a[i] == objetivo) { r->indice = i; break; }
    return NULL;
}
int main(void) {
    a = malloc((size_t)N * sizeof *a);
    if (!a) { perror("malloc"); return 1; }
    srand((unsigned)time(NULL));
    for (int i = 0; i < N; i++) a[i] = rand() % 1000000;
    printf("Numero a buscar: ");
    if (scanf("%d", &objetivo) != 1) { free(a); return 1; }

    pid_t p1 = fork();
    if (p1 < 0) { perror("fork"); free(a); return 1; }
    if (p1 == 0) {
        pthread_t t1, t2;
        pthread_create(&t1, NULL, fecha_terminal, NULL);
        pthread_create(&t2, NULL, fecha_txt, NULL);
        pthread_join(t1, NULL); pthread_join(t2, NULL);
        free(a); _exit(0);
    }

    pid_t p2 = fork();
    if (p2 < 0) { perror("fork"); waitpid(p1, NULL, 0); free(a); return 1; }
    if (p2 == 0) {
        pthread_t t1, t2;
        Rango r1 = {0, N/2, -1}, r2 = {N/2, N, -1};
        pthread_create(&t1, NULL, buscar, &r1);
        pthread_create(&t2, NULL, buscar, &r2);
        pthread_join(t1, NULL); pthread_join(t2, NULL);
        if (r1.indice >= 0) printf("Hilo 1 encontro indice %d\n", r1.indice);
        else if (r2.indice >= 0) printf("Hilo 2 encontro indice %d\n", r2.indice);
        else puts("Numero no encontrado");
        sleep(21);
        free(a); _exit(0);
    }
    waitpid(p1, NULL, 0); waitpid(p2, NULL, 0);
    free(a); puts("Ambos procesos terminaron.");
    return 0;
}
