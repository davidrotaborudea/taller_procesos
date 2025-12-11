#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main(void) {
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        // Hijo: termina rápidamente
        printf("Hijo: PID=%d, PPID=%d. Voy a terminar ya.\n", getpid(), getppid());
        return 0;
    } else {
        // Padre: no hace wait(), solo duerme
        printf("Padre: PID=%d, hijo PID=%d. No voy a hacer wait(), solo duermo.\n", getpid(), pid);
        sleep(60); // tiempo suficiente para inspeccionar
        printf("Padre: termino.\n");
    }

    return 0;
}
