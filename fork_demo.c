#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main(void) {
    printf("Soy el proceso original. Mi PID es %d\n", getpid());

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        // Proceso hijo
        printf("  [HIJO] PID=%d, PPID=%d\n", getpid(), getppid());
        sleep(5);
        printf("  [HIJO] Termino.\n");
    } else {
        // Proceso padre
        printf("[PADRE] Creé un hijo con PID=%d\n", pid);
        sleep(7);
        printf("[PADRE] Termino.\n");
    }

    return 0;
}
