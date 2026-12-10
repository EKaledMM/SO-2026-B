#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#define NUM_HIJOS 3
#define NUM_ITERACIONES 50

// Lógica del hijo: recibe su tipo, así otro tipo de hijo = otro caso aquí
void ejecutarHijo(int tipoHijo) {
    for (int k = NUM_ITERACIONES; k >= 1; k--) {
        printf("H%d PID=%d k=%d\n", tipoHijo, getpid(), k);
    }
    exit(0); // el hijo termina aquí; si no, seguiría el for del padre y crearía nietos
}

// Encapsula el fork y el manejo de error
pid_t crearHijo(int tipoHijo) {
    pid_t pid = fork();

    switch (pid) {
        case -1:                       // Error
            perror("Error en fork");
            exit(1);
        case 0:                        // Hijo
            ejecutarHijo(tipoHijo);    // nunca regresa
            break;
        default:                       // Padre
            break;
    }
    return pid;
}

int main(void) {
    for (int i = 1; i <= NUM_HIJOS; i++) {
        crearHijo(i);
    }

    for (int i = 1; i <= NUM_HIJOS; i++) {
        wait(NULL);                    // el padre espera a todos los hijos
    }

    printf("Padre PID=%d terminó\n", getpid());
    return 0;
}
