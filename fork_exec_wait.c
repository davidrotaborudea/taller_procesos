#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void) {
    printf("PADRE: mi PID es %d\n", getpid());

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        // Proceso hijo
        syscall(SYS_getpid);

        printf("  HIJO: mi PID es %d. Voy a ejecutar 'ls -l'.\n", getpid());
        printf("  HIJO: me reemplazo a mí mismo con otro programa usando exec.\n");

        execlp("./hola_proceso", (char *)NULL);

        // Si llegamos aquí es que exec falló
        perror("execlp");
        _exit(1);
    } else {
        // Proceso padre
        int status;
        printf("PADRE: creé un hijo con PID=%d. Ahora voy a esperar a que termine (wait).\n", pid);

        if (waitpid(pid, &status, 0) == -1) {
            perror("waitpid");
            return 1;
        }

        if (WIFEXITED(status)) {
            printf("PADRE: el hijo terminó normalmente con código de salida %d.\n",
                   WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("PADRE: el hijo terminó por una señal (%d).\n",
                   WTERMSIG(status));
        } else {
            printf("PADRE: el hijo terminó de una forma no estándar.\n");
        }

        printf("PADRE: ya terminó mi hijo, ahora termino yo.\n");
    }

    return 0;
}
