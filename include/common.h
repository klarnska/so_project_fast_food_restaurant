#ifndef COMMON_H
#define COMMON_H

#include <sys/types.h>

#define NUM_DISHES 6
#define NUM_DRINKS 3
#define NUM_ITEMS 9
#define NUM_TILLS 4

#define LIM_WC_WOMAN 3
#define LIM_WC_MAN 4
#define LIM_WC_DIS 1


//tablica semaforow
enum {
    SEM_SHM_MUTEX = 0,
    SEM_RESTAURANT_K,
    SEM_WC_WOMEN,
    SEM_WC_MEN,
    SEM_WC_DISABLED,
    SEM_LOG_MUTEX,
    SEM_COUNT
};

typedef struct {
int containers[NUM_ITEMS];
int containers_max[NUM_ITEMS];
int active_till[NUM_TILLS];
int customers_in;
int evacuation;
pid_t pid_manager;
pid_t pid_cook;
pid_t pid_tills[NUM_TILLS];
} Shared;

typedef struct {
long mtype;
pid_t client_pid;
int action_type;
int order[NUM_ITEMS];
int priority;
} MsgOrder;

void die(const char *msg);

#endif
