#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <stdlib.h>

void print_mode(const char *path) {
    struct stat st;
    if (stat(path, &st) == -1) {
        perror("stat"); // Metadatos
        return;
    }
    printf("Modo actual de %s: %03o\n", path, st.st_mode & 0777);
}

int main(void) {
    const char *fname = "secreto_cap.txt";

    // Mostrar umask actual (truco: leer y restaurar)
    mode_t old = umask(0);
    umask(old);
    printf("Umask actual: %03o\n", old);

    // Crear archivo con permisos 0666 (antes de umask)
    int fd = open(fname, O_CREAT | O_WRONLY | O_TRUNC, 0777);
    if (fd == -1) {
        perror("open");
        return 1;
    }
    printf("open() OK, fd = %d\n", fd);
    print_mode(fname);

    write(fd, "Linea 1\n", 8);

    

    close(fd);
    return 0;
}