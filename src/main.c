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
    if (argc >= 2) {
        char *endptr = NULL;
        errno = 0;
        long val = strtol(argv[1], &endptr, 10); // jezeli podano limit - ustawienie
        if (errno == ERANGE || endptr == argv[1] || *endptr != '\0' || val <= 0 || val > INT_MAX ) {
            fprintf(stderr, "Program error - %s. (client limit > 0)\n", argv[0]);
            return EXIT_FAILURE;
        }
        limit_c = (int)val;
    }

    FILE *fp = fopen(LOG_FILE, "w");
    if (fp != NULL) {
        fclose(fp);
    }

    //obsluga sigint
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = handler_sigint;
    if (sigaction(SIGINT, &sa, 0) == -1) {
        die("Program terminated (SIGINT)\n)");
    }


    //inicjalizacja pamieci dzielonej
    int shmid = create_shm();
    Shared *state = attach_shm(shmid);
    memset(state, 0, sizeof(Shared));

    state->limit_k = limit_c;
    state->restaurant_open = 1;
    for (int i = 0; i < NUM_ITEMS; i++) {
        state->containers_max[i] = CONTAINER_CAPS[i];
        state->containers[i] = CONTAINER_CAPS[i] /2;
    }
    state->active_till[0] = TILL_OPEN;
    state->active_till[1] = TILL_OPEN;
    state->active_till[2] = TILL_CLOSED;
    state->active_till[3] = TILL_CLOSED;


    //incjalizacja semaforow
    int semid = create_sem();
    init_sem(semid, SEM_SHM_MUTEX, 1);
    init_sem(semid, SEM_WC_MEN, LIM_WC_MEN);
    init_sem(semid, SEM_WC_WOMEN, LIM_WC_WOMEN);
    init_sem(semid, SEM_WC_DISABLED, LIM_WC_DISABLED);
    init_sem(semid, SEM_RESTAURANT_K, limit_c);
    init_sem(semid, SEM_LOG_MUTEX, 1);
    log_msg(semid, GREEN,"[MAIN] Initializing (Limit K = %d)...\n", limit_c);

    //inicjalizacja kolejki komunikatow
    int msgid_tills[NUM_TILLS];

    for (int i = 0; i < NUM_TILLS; i++) {
        msgid_tills[i] = create_msg(PROJ_MSG_TILL(i));
    }
    int msgid_reply = create_msg(PROJ_MSG_REPLY);
    //uruchomienie procesow

    pid_t pid_cook = spawn_process("./cook", NULL);
    state->pid_cook = pid_cook;

    pid_t pid_manager = spawn_process("./manager", NULL);
    state->pid_manager = pid_manager;

    pid_t pid_tills[NUM_TILLS];
    for (int i = 0; i < NUM_TILLS; i++) {
        char till_id[8];
        snprintf(till_id, sizeof(till_id), "%d", i);
        pid_tills[i] = spawn_process("./staff", till_id);
        state->pid_tills[i] = pid_tills[i];
    }

    log_msg(semid, GREEN, "[MAIN] Restarant opened (Close with CTRL+C).");

    while (flag) {
        pause();
    }

    log_msg(semid, GREEN,"\n[MAIN] Closing the restaurant... \n");

    //zamykanie i sprzatanie zasobow

    kill(pid_cook, SIGTERM);
    kill(pid_manager, SIGTERM);
    for (int i = 0; i < NUM_TILLS; i++) {
        kill(pid_tills[i], SIGTERM);
    }

    while (wait(NULL) > 0 || errno == EINTR) {
        if (errno == ECHILD) {
            break;
        }
    }

    detach_shm(state);
    remove_shm(shmid);
    remove_sem(semid);
    for (int i = 0; i < NUM_TILLS; i++) {
        remove_msg(msgid_tills[i]);
    }
    remove_msg(msgid_reply);

    printf(GREEN"[MAIN] All resources cleaned and removed. Closing..." CLR_RESET"\n");
    return EXIT_SUCCESS;


}
