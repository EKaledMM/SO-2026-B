#include <stdio.h>
#include <pthread.h>
#include <unistd.h>   // getpid() (faltaba en la diapositiva)

void *thread(void *arg);

int main(int argc, char **argv)
{
    int pid;
    pthread_t tid;

    pid = pthread_create(&tid, NULL, thread, NULL);
    if (pid != 0) {   // pthread_create devuelve 0 si salió bien (en la diapositiva decía < 0)
        printf("Error en la creacion del Thread\n");
        return 1;
    }

    while (1) {
        printf("\tP=%d\n", getpid());
    }
}

void *thread(void *arg)
{
    while (1) {
        printf("\t\t\t H=%d\n", getpid());
    }
    return NULL;
}
