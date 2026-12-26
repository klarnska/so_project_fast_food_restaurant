#ifndef COMMON_H
#define COMMON_H

#include <sys/types.h>


#define NUM_DISHES 6
#define NUM_DRINKS 3
#define NUM_ITEMS 9
#define NUM_TILLS 4

#define LIM_WC_WOMEN 3
#define LIM_WC_MEN 4
#define LIM_WC_DISABLED 1

#define IPC_PERMS 0600
#define PROJ_SEM 'S'
#define PROJ_MSG 'Q'
#define PROJ_SHM 'M'

#define CLR_RESET "\033[0m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define BOLD "\033[1m"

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

//stan restauracji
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
key_t get_ipc_key(char proj_id);

int create_shm();
int get_shm();
Shared *attach_shm(int shmid);
void detach_shm(Shared *state);
void remove_shm(int shmid);

int create_sem();
int get_sem();
void init_sem(int semid, int sem_num, int val);
int sem_wait(int semid, int sem_num, int flags);
void sem_signal(int semid, int sem_num);
void remove_sem(int sem_id);

int create_msg();
int get_msg();
void remove_msg(int msgid);

#endif
