#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    pid_t hijos[3];
    printf("proceso 1 (padre), PID=%d\n", getpid());
    fflush(stdout);
    for (int i = 0; i < 3; i++) {
        pid_t p = fork();
        if (p < 0) { perror("fork"); return 1; }
        if (p == 0) {
            if (i == 0) execlp("ls", "ls", "-l", (char *)NULL);
            if (i == 1) execlp("touch", "touch", "texto.txt", (char *)NULL);
            if (i == 2) execlp("sh", "sh", "-c", "cat *.c", (char *)NULL);
            perror("exec"); _exit(127);
        }
        hijos[i] = p;
    }
    for (int i = 0; i < 3; i++) waitpid(hijos[i], NULL, 0);
    return 0;
}
