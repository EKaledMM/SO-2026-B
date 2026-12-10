#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

// Rutina que ejecuta cada hijo.
// numProceso (1, 2, 3...) define cuántos tabuladores se imprimen,
// así cada hijo sale en su propia "columna" y se ve cómo alternan.
void proceso(unsigned numProceso) {
    unsigned i = 1;
    unsigned t;

    while (1) {
        for (t = 0; t <= numProceso; t++) {
            printf("\t");
        }
        printf("<%d,%u>\n", getpid(), i++);
        fflush(stdout);
    }
}

int main(void) {
    unsigned i;
    pid_t pid;

    for (i = 1; i <= 3; i++) {
        pid = fork();

        switch (pid) {
            case -1: // Error
                printf("Error\n");
                exit(1);

            case 0: // Hijo
                proceso(i);
                exit(0); // nunca se alcanza porque proceso() es infinito

            default: // Padre
                break;
        }
    }

    // El padre espera a sus 3 hijos (se detiene con Ctrl + C)
    for (i = 1; i <= 3; i++) {
        wait(NULL);
    }

    return 0;
}
