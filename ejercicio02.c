#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    int p2h[2], h2p[2];
    int v[10] = {5,10,15,20,25,30,35,40,45,50};
    double promedio;
    if (pipe(p2h) == -1 || pipe(h2p) == -1) { perror("pipe"); return 1; }

    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return 1; }
    if (pid == 0) {
        close(p2h[1]); close(h2p[0]);
        int recibidos[10];
        if (read(p2h[0], recibidos, sizeof recibidos) != sizeof recibidos) _exit(2);
        long suma = 0;
        for (int i = 0; i < 10; i++) suma += recibidos[i];
        promedio = (double)suma / 10.0;
        if (write(h2p[1], &promedio, sizeof promedio) != sizeof promedio) _exit(3);
        close(p2h[0]); close(h2p[1]);
        _exit(0);
    }
    close(p2h[0]); close(h2p[1]);
    if (write(p2h[1], v, sizeof v) != sizeof v) { perror("write"); return 1; }
    close(p2h[1]);
    if (read(h2p[0], &promedio, sizeof promedio) != sizeof promedio) {
        perror("read"); return 1;
    }
    close(h2p[0]); waitpid(pid, NULL, 0);
    printf("Promedio recibido: %.2f\n", promedio);
    return 0;
}
