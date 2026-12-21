#include <limits.h>
#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
#include <sys/errno.h>

#include "common.h"

static volatile sig_atomic_t flag = 1;

void handler_sigint(int signum) {
    (void) signum;
    flag = 0;

}

pid_t spawn_process(const char *prog_path, const char *arg) {
    pid_t pid = fork();
    if (pid == -1) {
        die("fork() failure (spawn_process)\n");
    }
    else if (pid == 0) {
        execl(prog_path, prog_path, arg, (char*)NULL);
        die("execl() failure (spawn_process)\n");
    }
    return pid;
}

int main(int argc, char *argv[]) {
    int limit_c = 20; //limit defaultowy klientow w lokalu
    if (argc > 2) {
        char *endptr = NULL;
        errno = 0;
        long val = strtol(argv[1], &endptr, 10); // jezeli podano limit - ustawienie
        if (errno == ERANGE || endptr == argv[1] || *endptr != '\0' || val <= 0 || val > INT_MAX ) {
            fprintf(stderr, "Program error - %s. (limit klientow > 0)\n", argv[0]);
            return EXIT_FAILURE;
        }
        limit_c = (int)val;
    }
    //obsluga sigint
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = handler_sigint;
    if (sigaction(SIGINT, &sa, 0) == -1) {
        die("Program terminated (SIGINT)\n)");
    }

    printf("[MAIN] Initializing (Limit K = %d)...\n", limit_c);

    //inicjalizacja pamieci dzielonej
    int shmid = create_shm();
    Shared *state = attach_shm(shmid);
    memset(state, 0, sizeof(Shared));

    //incjalizacja semaforow
    int semid = create_sem();
    init_sem(semid, SEM_SHM_MUTEX, 1);
    init_sem(semid, SEM_WC_MEN, LIM_WC_MEN);
    init_sem(semid, SEM_WC_WOMEN, LIM_WC_WOMEN);
    init_sem(semid, SEM_WC_DISABLED, LIM_WC_DISABLED);
    init_sem(semid, SEM_RESTAURANT_K, limit_c);
    init_sem(semid, SEM_LOG_MUTEX, 1);

    //inicjalizacja kolejki komunikatow
    int msgid = create_msg();

    //uruchomienie procesow

    pid_t pid_cook = spawn_process("./cook", NULL);
    pid_t pid_manager = spawn_process("./manager", NULL);

    pid_t pid_tills[NUM_TILLS];
    //.. tu otwieranie kas


    while (flag) {
        pause();
    }

    //zabijanie procesow, usuwanie zasobow tu

    return EXIT_SUCCESS;


}
