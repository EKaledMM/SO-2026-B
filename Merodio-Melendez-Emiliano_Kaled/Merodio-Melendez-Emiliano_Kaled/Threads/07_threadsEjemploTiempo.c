#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define DURATION_SECONDS 3   // cuántos segundos corre cada ciclo

void *thread(void *arg);

int main(int argc, char **argv)
{
    int pid;
    pthread_t tid;
    time_t inicio;

    pid = pthread_create(&tid, NULL, thread, NULL);
    if (pid != 0) {
        printf("Error en la creacion del Thread\n");
        return 1;
    }

    inicio = time(NULL);
    while (time(NULL) - inicio < DURATION_SECONDS) {
        printf("\tP=%d\n", getpid());
    }

    pthread_join(tid, NULL);   // espera a que el hilo creado termine
    return 0;
}

void *thread(void *arg)
{
    time_t inicio = time(NULL);

    while (time(NULL) - inicio < DURATION_SECONDS) {
        printf("\t\t\t H=%d\n", getpid());
    }
    return NULL;
}
