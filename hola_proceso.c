#include <stdio.h>
#include <unistd.h>

int main(void) {
    printf("Hola, soy un PROGRAMA ejecutándose como PROCESO.\n");
    printf("Mi PID (Process ID) es: %d\n", getpid());

    int i = 1;

    while (1) {
        // Bucle “rápido” de 1000000 iteraciones
        for (int j = 1; j <= 1000000; j++) {
            printf("Ciclo externo %d, repetición interna %d, sigo vivo...\n", i, j);
        }

        // Pausa después de las 10000000 impresiones
        printf("Terminé 10000000 repeticiones del ciclo %d, ahora duermo 5 segundos...\n", i);
        sleep(5);

        i++;
    }

    return 0;
}
