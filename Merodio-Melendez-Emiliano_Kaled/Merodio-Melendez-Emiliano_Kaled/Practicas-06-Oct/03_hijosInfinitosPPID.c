#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    int i;
    pid_t pid;

    for (i = 1; i <= 3; i++) {
        pid = fork();

        switch (pid) {
            case -1: // Error
                printf("Error\n");
                exit(1);

            case 0: // Hijo
                while (1) {
                    sleep(2);
                    printf("H=%d PPID=%d\n", getpid(), getppid());
                }

            default: // Padre
                break;
        }
    }

    // El padre espera a sus 3 hijos (nunca terminan, se detiene con Ctrl + C)
    for (i = 1; i <= 3; i++) {
        wait(NULL);
    }

    return 0;
}
