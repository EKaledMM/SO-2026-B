#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

static volatile sig_atomic_t terminar = 0;

// Ctrl + C en el padre: solo marca la bandera para salir ordenadamente
void manejadorSigint(int senal) {
    (void)senal;
    terminar = 1;
}

// Rutina del hijo: queda dormido, sin consumir procesador
void proceso(void) {
    while (1) {
        pause();
    }
}

int main(void) {
    unsigned contador = 0;
    pid_t pid;

    signal(SIGINT, manejadorSigint);

    printf("Padre PID=%d creando procesos hasta llegar al maximo...\n", getpid());

    while (!terminar) {
        pid = fork();

        if (pid == -1) {
            // Aqui se llego al maximo de procesos (errno = EAGAIN)
            perror("fork");
            break;
        }

        if (pid == 0) {                  // Hijo
            signal(SIGINT, SIG_DFL);     // Ctrl + C debe matar a los hijos
            proceso();
            exit(0);                     // nunca se alcanza
        }

        // Padre: lista el hijo recien creado
        contador++;
        printf("Hijo #%u PID=%d\n", contador, pid);
    }

    printf("Total de hijos creados: %u\n", contador);

    // Programa infinito: el padre sigue vivo hasta Ctrl + C
    while (!terminar) {
        sleep(1);
    }

    // Limpieza: espera a los hijos (ya recibieron Ctrl + C) para no dejar zombis
    while (wait(NULL) > 0) {
    }

    printf("Padre terminado\n");
    return 0;
}
