#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void) {
    pid_t pid = fork();

    switch (pid) {
        case -1:  // Error
            perror("Error de creacion");
            exit(1);
        case 0:   // Hijo
            printf("[HIJO]  PID=%d  PPID=%d\n", getpid(), getppid());
            break;
        default:  // Padre: fork() le regresa el PID del hijo
            printf("[PADRE] PID=%d  hijo=%d\n", getpid(), pid);
            wait(NULL);
            break;
    }
    return 0;
}
