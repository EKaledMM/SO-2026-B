#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    int i, k;
    pid_t pid;

    for (i = 1; i <= 3; i++) {
        pid = fork();

        switch (pid) {
            case -1: // Error
                printf("Error\n");
                exit(1);

            case 0: // Hijo
                for (k = 50; k >= 1; k--) {
                    printf("H=%d \n", getpid());
                }
                exit(0); // sin esto el hijo seguiría el for del padre y crearía nietos

            default: // Padre
                break;
        }
    }

    // El padre espera a sus 3 hijos
    for (i = 1; i <= 3; i++) {
        wait(NULL);
    }

    return 0;
}
