#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "common.h"
#include "../include/common.h"

static volatile sig_atomic_t flag_cook = 1;

static void sig_handler(int signo) {
    (void)signo;
    flag_cook = 0;
}
int main(void) {
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = sig_handler;
    sigemptyset(&sa.sa_mask);

    if (sigaction(SIGINT, &sa, NULL) == -1 || sigaction(SIGTERM, &sa, NULL) == -1) {
        die("Cook terminated (sigaction)");
    }

    int shmid = get_shm();
    Shared *state = attach_shm(shmid);
    int semid = get_sem();

    sem_wait(semid, SEM_LOG_MUTEX, 0);
    printf("[COOK] Starting cook shift (PID: %d)\n", getpid());
    fflush(stdout);
    sem_signal(semid, SEM_LOG_MUTEX);

    int next_item = 0;

    while (flag_cook) {
        int items_to_cook = -1;
        sem_wait(semid, SEM_SHM_MUTEX, 0);

        //ewakuacja
        if (state->evacuation) {
            sem_signal(semid, SEM_SHM_MUTEX);
            break;
        }

        for (int offset = 0; offset < NUM_ITEMS; offset++) {
            int idx = (next_item + offset) % NUM_ITEMS;
            if (state->containers[idx] < state->containers_max[idx]) {
                items_to_cook = idx;
                next_item = (idx + 1) % NUM_ITEMS;
                break;
            }
        }


        sem_signal(semid, SEM_SHM_MUTEX);
        if (items_to_cook == -1) {
            sleep(1);
            continue;
        }

        sleep(1);
        if (!flag_cook) {
            break;
        }

        int current = 0;
        int max_cap = 0;
        int added = 0;

        sem_wait(semid, SEM_SHM_MUTEX, 0);
        if (!state->evacuation && state->containers[items_to_cook] < state->containers_max[items_to_cook]) {
            state->containers[items_to_cook]++;
            current = state->containers[items_to_cook];
            max_cap = state->containers_max[items_to_cook];
            added = 1;
        }
        sem_signal(semid, SEM_SHM_MUTEX);

        if (added) {
            sem_wait(semid, SEM_LOG_MUTEX, 0);
            printf("[COOK] Added dish numer %d (%d/%d)\n)", items_to_cook, current, max_cap);
            fflush(stdout);
            sem_signal(semid, SEM_LOG_MUTEX);
        }
    }
        sem_wait(semid, SEM_LOG_MUTEX, 0);
        printf("[COOK] Finishing shift... \n");
        fflush(stdout);
        sem_signal(semid, SEM_LOG_MUTEX);

        detach_shm(state);
        return EXIT_SUCCESS;

}