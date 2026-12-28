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

#define TILL_CLOSED 0
#define TILL_OPEN 1
#define TILL_CLOSING 2

#define PRIO_DISABLED 1
#define PRIO_REGULAR 2

#define WC_FEE 5.0
#define LOG_FILE "raport.txt"

#define IPC_PERMS 0600
#define PROJ_SEM 'S'
#define PROJ_MSG 'Q'
#define PROJ_SHM 'M'
#define PROJ_MSG_REPLY 'R'
#define PROJ_MSG_TILL(i) ((char)('1' + (i)))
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
    int queue_len[NUM_TILLS];
    int active_till[NUM_TILLS];
    int limit_k;
int customers_in;
int evacuation;
    int restaurant_open;
    double total_revenue;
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
    int till_id;
    pid_t till_pid;
    int missing_item;
    int replacement_item;
    double total_price;
} MsgOrder;

#define MSG_SIZE (sizeof(MsgOrder) - sizeof(long))

extern const char *MENU_NAMES[NUM_ITEMS];
extern const double MENU_PRICES[NUM_ITEMS];
extern const int CONTAINER_CAPS[NUM_ITEMS];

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

int create_msg(char proj_id);
int get_msg(char proj_id);
void remove_msg(int msgid);

void log_msg(int semid, const char *clr, const char *fmt, ... );
#endif
