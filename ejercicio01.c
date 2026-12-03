#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>

int main(void) {
    for (int i = 0; i < 3; i++) {
        pid_t pid = fork();
        if (pid < 0) { perror("fork"); return 1; }
        if (pid == 0) {
            srand((unsigned)(time(NULL) ^ getpid()));
            int segundos = 1 + rand() % 3;
            printf("Hijo %d: PID=%d PPID=%d espera=%d s\n",
                   i + 1, getpid(), getppid(), segundos);
            fflush(stdout);
            sleep((unsigned)segundos);
            _exit(10 + i);
        }
    }
    puts("Padre: esperando a los hijos...");
    for (int i = 0; i < 3; i++) {
        int estado;
        pid_t pid = wait(&estado);
        if (pid < 0) { perror("wait"); return 1; }
        printf("Finalizo PID=%d codigo=%d\n", pid,
               WIFEXITED(estado) ? WEXITSTATUS(estado) : -1);
    }
    return 0;
}
