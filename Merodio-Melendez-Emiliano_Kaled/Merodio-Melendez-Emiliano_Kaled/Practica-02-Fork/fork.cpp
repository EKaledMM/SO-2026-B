#include <iostream>
#include <cstdlib>
#include <cstdio>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    pid_t pid = fork();

    switch (pid) {
        case -1:  // Error
            std::perror("Error de creacion");
            std::exit(1);
        case 0:   // Hijo
            std::cout << "[HIJO]  PID=" << getpid() << "  PPID=" << getppid() << std::endl;
            break;
        default:  // Padre: fork() le regresa el PID del hijo
            std::cout << "[PADRE] PID=" << getpid() << "  hijo=" << pid << std::endl;
            wait(nullptr);
            break;
    }
    return 0;
}
